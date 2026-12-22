# PokeWalker

ESP32 project making a similar device as the Nintendo Pokewalker. 

## What it does

- Tracks movement using an MPU6050 accelerometer
- Detects steps and updates game state in real time
- Renders UI on a SSD1306 OLED display
- More to come ... :)

## Stack

### Hardware

- 1x ESP32-S3-WROOM-1 / N16R8
- 1x MPU6050 IMU
- 1x SSD1306 0.96" OLED Screen
- 3x 3-pinned buttons, out toggles pin HIGH on click.
- A bunch of wires and some breadboards
- USB-C cable for flashing

### Tech Stack

- PlatformIO
- Arduino / C++17
- Adafruit GFX
- Adafruit SSD1306
- Adafruit MPU6050
- TensorflowLite

[ Currently migrating from Arduino to ESP-IDF ]

## Setup

### Wiring

All devices uses 3.3V

I2C:
- SDA = Pin 8
- SCL = Pin 9
Both IMU and OLED uses I2C

Buttons:
- Blue  : Pin 39
- Black : Pin 38
- Red   : Pin 41

For reference:

<img src="msc\imgs\project081826.jpg" alt="The ESP32 connected to the different hardware components" style="min-width: 200px; width: 30%; height: auto;" />

### How to run

1. Install PlatformIO.
2. Open the project in VS Code or another supported editor.
3. Build and flash the firmware(with the ESP32 plugged in) in a PlatformIO terminal:

   pio run -t upload

4. Optional: open the serial monitor for debugging:

   pio device monitor

In [`clf-model/`](./clf-model) you can also find all files related to the walking-recognition classification model used in this project.

Please contact me for questions or help :)
