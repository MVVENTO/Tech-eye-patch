# ✨ Magical Anime Eye + Chakra Alignment

A fantasy-inspired interactive mini-game built with the **Waveshare ESP32-S3 Touch LCD 2.1**. Featuring an animated anime eye, colorful chakra alignment mechanics, and a magical awakening sequence, this project transforms a small touchscreen into an interactive mystical experience.

The game combines embedded programming, touchscreen interaction, visual animation, and fantasy-inspired design — all running directly from the ESP32-S3's flash memory without an SD card.

## 🌙 Project Overview

The experience begins with a large, animated anime eye displayed on the circular-themed touchscreen interface.

Tap the eye to enter the Chakra Alignment mini-game. Your objective is to activate seven glowing chakra points in the correct order, moving from the bottom of the screen to the top.

Once all seven chakras are aligned, the eye awakens, triggering a magical visual effect with glowing rings and sparkling accents.

**Features:**
- 👁️ Animated anime eye with open, half-closed, and closed frames.
- ✨ Automatic blinking animation.
- 🌈 Seven colorful chakra alignment points.
- 👆 Capacitive touchscreen gameplay.
- 🔮 Animated awakening sequence.
- 💜 Custom RGB565 graphics and visual effects.
- ⚡ Direct JPEG decoding from embedded flash memory.
- 💾 No SD card required.

## 🛠️ Hardware

**Main hardware:**
- Waveshare ESP32-S3 Touch LCD 2.1 (480 × 480).
- ESP32-S3 microcontroller.
- ST7701 display driver.
- CST820 capacitive touch controller.

**Additional hardware requirements:**
- USB connection for programming and power.
- Computer with Arduino IDE.

No additional sensors, external storage, or wireless connectivity are required.

## 💻 Software & Libraries

The project uses the Arduino framework and the following libraries:

| Library | Purpose |
|---|---|
| Arduino.h | ESP32 Arduino framework |
| pgmspace.h | Flash memory access |
| math.h | Mathematical calculations and visual effects |
| JPEGDEC | Decoding embedded JPEG images |
| I2C_Driver | Waveshare I2C communication |
| TCA9554PWR | GPIO expander and power control |
| Display_ST7701 | Display initialization and rendering |
| Touch_CST820 | Capacitive touchscreen input |

**External library installation:**

Install `JPEGDEC` by Larry Bank through the Arduino IDE Library Manager.

The Waveshare driver files must also be included in the project.

## 📁 Project Structure

Organize the project files as follows:

```text
Magical_Anime_Eye_Chakra/
│
├── Magical_Anime_Eye_Chakra.ino
│
├── eye_open.h
├── eye_half.h
├── eye_closed.h
│
├── I2C_Driver.cpp
├── I2C_Driver.h
│
├── TCA9554PWR.cpp
├── TCA9554PWR.h
│
├── Display_ST7701.cpp
├── Display_ST7701.h
│
├── Touch_CST820.cpp
├── Touch_CST820.h
│
└── README.md
```

**Important:** Copy the original Waveshare driver `.cpp` and `.h` files into the project directory. The three eye image headers must also be present.

## ⚙️ Installation & Setup

### 1. Install Arduino IDE

Download and install the Arduino IDE.

### 2. Configure ESP32 Support

In Arduino IDE:
1. Open Preferences.
2. Add the Espressif ESP32 board package URL if it is not already configured.
3. Open Boards Manager.
4. Install the ESP32 board package.

### 3. Install JPEGDEC

1. Open Library Manager.
2. Search for `JPEGDEC`.
3. Install the library by Larry Bank.

### 4. Add Waveshare Drivers

Copy the original Waveshare driver files into the project directory:

- I2C_Driver
- TCA9554PWR
- Display_ST7701
- Touch_CST820

### 5. Add Embedded Eye Graphics

Include the following image header files:

- `eye_open.h`
- `eye_half.h`
- `eye_closed.h`

These contain the JPEG image data stored in program flash memory.

### 6. Upload the Project

1. Connect the Waveshare ESP32-S3 display to your computer.
2. Select the appropriate ESP32-S3 board in Arduino IDE.
3. Select the correct USB/serial port.
4. Open the `.ino` file.
5. Compile and upload.

Open Serial Monitor at **115200 baud** to view initialization messages.

Successful initialization displays:

`MAGICAL EYE + CHAKRA GAME READY (NO SD)`

## 🎮 How to Play

### Stage 1: The Awakening Eye

The game starts with an anime eye displayed across the screen.

The eye automatically blinks at random intervals.

**Action:** Tap anywhere on the eye to begin.

### Stage 2: Chakra Alignment

Seven glowing chakra points appear vertically on the screen.

Your objective is to activate each chakra in sequence, starting from the bottom and working upward.

| Order | Chakra | Traditional Color Association |
|---|---|---|
| 1 | Root | 🔴 Red |
| 2 | Sacral | 🟠 Orange |
| 3 | Solar Plexus | 🟡 Yellow |
| 4 | Heart | 🟢 Green |
| 5 | Throat | 🔵 Light Blue |
| 6 | Third Eye | 🟣 Indigo |
| 7 | Crown | 💜 Violet |

**Action:** Tap each glowing chakra point in the correct order.

Previously aligned points remain illuminated.

### Stage 3: The Eye Awakens

After successfully aligning all seven points:

- The original anime eye returns.
- Two magical rings illuminate around the eye.
- Twelve sparkling particles appear.
- An `EYE AWAKENED` message appears.

**Action:** Tap the screen to restart the mini-game.

### Navigation

| Gesture | Action |
|---|---|
| Tap the eye | Start the game |
| Tap the active chakra | Align the next point |
| Tap after awakening | Restart |
| Swipe downward from the top edge | Return to the eye |

## 🎨 Graphics & Animation

The visual interface is rendered directly using RGB565 color values.

**Eye animation:**

Three embedded JPEG frames create the blinking animation:

- `eye_open.h`
- `eye_half.h`
- `eye_closed.h`

JPEGDEC decodes the images directly from memory and sends the resulting pixels to the display.

**Chakra graphics:**

The seven chakra points are drawn programmatically using:
- Filled circles.
- Circular outlines.
- Highlight effects.
- RGB565 color values.
- A custom compact 5×7 bitmap font.

**Awakening effects:**

The completion screen uses mathematical calculations to position twelve sparkling particles around the eye, accompanied by two decorative rings.

## 🧠 Technical Implementation

This project demonstrates several embedded systems concepts:

- ESP32-S3 embedded development.
- Capacitive touchscreen input handling.
- State-based game architecture.
- JPEG decoding from flash memory.
- Direct display rendering.
- Custom graphics primitives.
- Touch gesture detection.
- Non-blocking timing with `millis()`.
- Randomized animation intervals.

**Game states:**

| State | Description |
|---|---|
| 0 | Animated eye idle screen |
| 1 | Chakra alignment mini-game |
| 2 | Eye awakened / completion screen |

## 🔧 Troubleshooting

**Display remains blank**
- Verify the Waveshare display driver files.
- Check the board selection.
- Verify display initialization.

**Eye images do not appear**
- Confirm all three image headers are included.
- Verify that the embedded JPEG arrays and their corresponding length variables exist.
- Check Serial Monitor for JPEG decoding errors.

**Touchscreen does not respond**
- Verify CST820 initialization.
- Confirm I2C communication.
- Check that the correct Waveshare touch driver is being used.

**Compilation errors**
- Confirm JPEGDEC is installed.
- Verify all required `.h` and `.cpp` files are in the project.
- Check for duplicate or incompatible driver definitions.

## 🔮 Future Improvements

Potential enhancements include:

- Chakra-specific sound effects.
- Particle animations and glowing transitions.
- Animated chakra activation.
- Multiple difficulty levels.
- Customizable eye artwork.
- Haptic feedback.
- Additional mystical mini-games.
- A larger interactive fantasy experience.

## ⚠️ Disclaimer

This is a fictional, fantasy-inspired meditation-themed game. Chakra colors and symbolism are used as artistic inspiration. The project is intended for entertainment and creative exploration and is not a medical device, diagnostic tool, or scientifically validated wellness treatment.

## 💜 Credits

Created as an exploration of embedded systems, interactive art, anime-inspired graphics, and magical technology.

**Built with:** ESP32-S3 · Waveshare · Arduino · JPEGDEC

✨ *Awaken the eye. Align the energy. Unlock the magic.*
