# PokeWalker

ESP32 project inspired the Nintendo Pokewalker.

## What it does

- Tracks movement using an MPU6050 IMU
- Detects steps and updates game state in real time
- Saves and loads game state, and retrieves game sprites via LittleFs
- Renders UI on a SSD1306 OLED display
- To be continued... ( TinyML & BLE )

## Stack

### Hardware

- 1x ESP32-S3-WROOM-1 / N16R8
- 1x MPU6050 IMU
- 1x SSD1306 0.96" OLED Screen
- 3x 3-pinned buttons, out toggles pin HIGH on click.
- A bunch of wires and some breadboards
- USB-C cable for flashing

### Tech Stack

- PlatformIO using ESP-IDF
- C++17
- LittleFs
- TFLite / TinyML
- Some bash and python
- (Personally using WSL2, not verified on native Linux)

## Setup

### Wiring

All devices runs on 3.3V

I2C (IMU & OLED):
- SDA = Pin 8
- SCL = Pin 9

Buttons:
- Blue  : Pin 39
- Black : Pin 38
- Red   : Pin 41

For reference:

<img src="msc\imgs\project123026.jpg" alt="The ESP32 connected to the different hardware components" style="min-width: 200px; width: 30%; height: auto;transform: rotate(-90deg)" />

_Updated: 30.12.2026_

### How to run

1. Install PlatformIO.
2. Connect via USB, PIO must be able to detect the ESP-32 before it can flash.
3. To flash the ESP-32, I made a bash script `upload.bash` for WSL2 that gets the com port via windows and then runs the commands bellow on that port:

```bash
pio run -t upload    # Uploads the application and code
pio run -t buildfs   # Builds the file system image
pio run -t uploadfs  # Uploads and mounts the file system
pio device monitor   # Logging
```

Not implemented yet, but in [`clf-model/`](./clf-model) you can also find all files related to the walking-recognition classification model used in this project.

If you have any questions, feel free to contact me :)
andynesse04@gmail.com