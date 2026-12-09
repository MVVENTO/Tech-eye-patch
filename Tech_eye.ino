/* Magical Anime Eye + Chakra Alignment mini-game
   Waveshare ESP32-S3 Touch LCD 2.1 (480x480), no SD card.
   Copy the original Waveshare driver .cpp/.h files into this folder.
   Tap the eye to play. Tap the glowing chakra from bottom to top.
   Swipe down from the top edge to return to the eye.
   This is a fantasy meditation-inspired game, not a medical device.
*/
#include <Arduino.h>
#include <pgmspace.h>
#include <math.h>
#include "I2C_Driver.h"
#include "TCA9554PWR.h"
#include "Display_ST7701.h"
#include "Touch_CST820.h"
#include <JPEGDEC.h>
#include "eye_open.h"
#include "eye_half.h"
#include "eye_closed.h"

static const int W=480,H=480;
static uint16_t rowPixels[W];
static bool previousTouch=false;
static int touchEndX=0,touchEndY=0;
static int touchStartX=0,touchStartY=0;
static uint32_t nextBlink=0,lastTap=0,lastDraw=0;
static uint8_t screenMode=0; // 0 eye, 1 alignment, 2 awakened
static uint8_t aligned=0;
static uint32_t awakenedAt=0;
static const int chakraY[7]={395,345,295,245,195,145,95};
static const uint16_t chakraColor[7]={0xF800,0xFD20,0xFFE0,0x07E0,0x05FF,0x481F,0xB81F};

uint16_t rgb(uint8_t r,uint8_t g,uint8_t b){return ((r&248)<<8)|((g&252)<<3)|(b>>3);}
void rect(int x,int y,int w,int h,uint16_t c){
  if(x<0){w+=x;x=0;} if(y<0){h+=y;y=0;}
  if(x+w>W)w=W-x;if(y+h>H)h=H-y;
  if(w<=0||h<=0)return;
  for(int k=0;k<w;k++)rowPixels[k]=c;
  for(int yy=y;yy<y+h;yy++)LCD_addWindow(x,yy,x+w-1,yy,(uint8_t*)rowPixels);
}
void disk(int cx,int cy,int r,uint16_t c){
  for(int dy=-r;dy<=r;dy++){
    int half=(int)sqrtf((float)(r*r-dy*dy));
    rect(cx-half,cy+dy,2*half+1,1,c);
  }
}
void ring(int cx,int cy,int radius,int thickness,uint16_t c){
  for(int dy=-radius;dy<=radius;dy++){
    int outer=(int)sqrtf((float)(radius*radius-dy*dy));
    int inner=0;
    if(abs(dy)<radius-thickness)
      inner=(int)sqrtf((float)((radius-thickness)*(radius-thickness)-dy*dy));
    if(inner>0){rect(cx-outer,cy+dy,outer-inner+1,1,c);rect(cx+inner,cy+dy,outer-inner+1,1,c);}
    else rect(cx-outer,cy+dy,outer*2+1,1,c);
  }
}
// Compact 5x7 font for the game labels, letters A-Z and spaces.
const uint8_t font[][5]={
{0x7e,0x11,0x11,0x11,0x7e},{0x7f,0x49,0x49,0x49,0x36},
{0x3e,0x41,0x41,0x41,0x22},{0x7f,0x41,0x41,0x22,0x1c},
{0x7f,0x49,0x49,0x49,0x41},{0x7f,0x09,0x09,0x09,0x01},
{0x3e,0x41,0x49,0x49,0x7a},{0x7f,0x08,0x08,0x08,0x7f},
{0x00,0x41,0x7f,0x41,0x00},{0x20,0x40,0x41,0x3f,0x01},
{0x7f,0x08,0x14,0x22,0x41},{0x7f,0x40,0x40,0x40,0x40},
{0x7f,0x02,0x0c,0x02,0x7f},{0x7f,0x04,0x08,0x10,0x7f},
{0x3e,0x41,0x41,0x41,0x3e},{0x7f,0x09,0x09,0x09,0x06},
{0x3e,0x41,0x51,0x21,0x5e},{0x7f,0x09,0x19,0x29,0x46},
{0x46,0x49,0x49,0x49,0x31},{0x01,0x01,0x7f,0x01,0x01},
{0x3f,0x40,0x40,0x40,0x3f},{0x1f,0x20,0x40,0x20,0x1f},
{0x3f,0x40,0x38,0x40,0x3f},{0x63,0x14,0x08,0x14,0x63},
{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43}};
void label(const char* s,int x,int y,int scale,uint16_t c){
  while(*s){char a=*s++;if(a==' '){x+=6*scale;continue;}
    if(a>='a'&&a<='z')a-=32;
    if(a>='A'&&a<='Z'){
      const uint8_t* glyph=font[a-'A'];
      for(int xx=0;xx<5;xx++)for(int yy=0;yy<7;yy++)
        if(glyph[xx]&(1<<yy))rect(x+xx*scale,y+yy*scale,scale,scale,c);
    }
    x+=6*scale;
  }
}
// JPEGDEC library: install "JPEGDEC" by Larry Bank in Arduino Library Manager.
// Decode directly from the flash-embedded JPEG arrays, no SD card.
static JPEGDEC jpeg;
static int drawEyeBlock(JPEGDRAW *block) {
  LCD_addWindow(block->x, block->y,
                block->x + block->iWidth - 1,
                block->y + block->iHeight - 1,
                (uint8_t*)block->pPixels);
  return 1;
}
void showEyeFrame(uint8_t frame) {
  const uint8_t *data = eye_open_jpg;
  uint32_t len = eye_open_jpg_len;
  if (frame == 1) { data = eye_half_jpg; len = eye_half_jpg_len; }
  if (frame == 2) { data = eye_closed_jpg; len = eye_closed_jpg_len; }
  if (jpeg.openRAM((uint8_t*)data, (int)len, drawEyeBlock)) {
    jpeg.setPixelType(RGB565_LITTLE_ENDIAN);
    jpeg.decode(0, 0, 0);
    jpeg.close();
  } else {
    Serial.println("Unable to open embedded eye image");
  }
}
void eye(){ showEyeFrame(0); }
void blink(){
  showEyeFrame(1); delay(65);
  showEyeFrame(2); delay(100);
  showEyeFrame(1); delay(75);
  showEyeFrame(0);
}
void gameDraw(){
  rect(0,0,480,480,rgb(7,4,22));
  ring(240,240,223,2,rgb(52,30,90));
  ring(240,240,208,1,rgb(24,20,56));
  label("CHAKRA ALIGN",90,27,3,rgb(225,182,255));
  label("TAP THE GLOW",135,63,2,rgb(155,205,255));
  // vertical alignment path
  rect(238,95,4,300,rgb(43,38,72));
  for(int i=0;i<7;i++){
    int cy=chakraY[i];
    bool active=i==aligned;
    bool done=i<aligned;
    uint16_t color=chakraColor[i];
    if(active){ring(240,cy,31,3,color);ring(240,cy,38,1,rgb(120,100,170));}
    disk(240,cy,done?21:active?24:17,done||active?color:rgb(35,31,57));
    disk(233,cy-7,active?6:4,done||active?0xffff:rgb(75,65,100));
    if(done)ring(240,cy,26,2,0xffff);
  }
  label("BOTTOM TO TOP",111,441,2,rgb(170,158,225));
}
void awakenedDraw(){
  eye();
  // Sparkling rings around the original art (no SD needed)
  ring(240,240,215,4,rgb(185,105,255));
  ring(240,240,202,2,rgb(80,210,255));
  for(int i=0;i<12;i++){
    float a=i*6.2831853f/12.0f;
    int x=240+(int)(185*cosf(a));int y=240+(int)(185*sinf(a));
    disk(x,y,4,(i%2)?0xffff:rgb(255,145,235));
  }
  rect(125,418,230,36,rgb(17,8,42));
  label("EYE AWAKENED",135,429,2,rgb(245,200,255));
}
void startGame(){screenMode=1;aligned=0;gameDraw();}
void handleTap(int x,int y){
  if(screenMode==0){startGame();return;}
  if(screenMode==2){startGame();return;}
  if(screenMode==1){
    if(aligned<7 && abs(x-240)<55 && abs(y-chakraY[aligned])<37){
      aligned++;
      if(aligned==7){screenMode=2;awakenedAt=millis();awakenedDraw();}
      else gameDraw();
    }
  }
}
void setup(){
  Serial.begin(115200);delay(400);
  I2C_Init();TCA9554PWR_Init(0x00);Set_EXIO(EXIO_PIN8,Low);
  LCD_Init();Touch_Init();randomSeed(micros());
  eye();nextBlink=millis()+4000;
  Serial.println("MAGICAL EYE + CHAKRA GAME READY (NO SD)");
}
void loop(){
  Touch_Read_Data();bool down=touch_data.points>0;
  uint32_t now=millis();
  if(down&&!previousTouch){touchStartX=touch_data.x;touchStartY=touch_data.y;}
  if(!down&&previousTouch&&now-lastTap>220){
    int x=touch_data.x,y=touch_data.y;
    // Some CST820 drivers reset coordinates upon release; track final while down below.
    x=touchEndX;y=touchEndY;
    if(touchStartY<170 && y-touchStartY>85){screenMode=0;eye();nextBlink=millis()+4000;}
    else if(abs(x-touchStartX)<45&&abs(y-touchStartY)<45)handleTap(x,y);
    lastTap=millis();
  }
  if(down){touchEndX=touch_data.x;touchEndY=touch_data.y;}
  previousTouch=down;
  if(screenMode==0&&(int32_t)(millis()-nextBlink)>=0){blink();nextBlink=millis()+random(3500,6500);}
  delay(15);
}
