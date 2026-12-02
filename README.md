# ESP32 Simulated Radar Demo (240x240 GC9A01)

A real-time simulated radar display built for an **ESP32** microcontroller and a **240x240 circular GC9A01 TFT display** using the `TFT_eSPI` graphics library.

## Features

- **Rotating Radar Sweep:** Continuous angular sweep animation across a circular radar grid (`RADIUS = 110` px centered at `120, 120`).
- **Classic Radar Aesthetic:** Black background with green radar grid lines and sweep effect.
- **Dynamic Target Simulation:** Simulates independent moving targets inside the radar perimeter:
  - **4 red targets** (hostiles / enemies)
  - **3 blue targets** (allies)
- **Smooth Waypoint Navigation:** Each target moves toward a randomly generated waypoint at variable speed and picks a new destination upon arrival.

## Hardware Requirements

- **Microcontroller:** ESP32 Dev Module
- **Display:** 1.28" Round TFT LCD Display, 240x240 resolution, **GC9A01** driver (SPI)
- **Wiring:** Standard SPI connection (adjust pins in `TFT_eSPI`'s `User_Setup.h` according to your wiring)

## Software & Libraries

- **IDE:** Arduino IDE (tested on v2.3.11)
- **Board Package:** `esp32` by Espressif Systems
- **Library:** [`TFT_eSPI`](https://github.com/Bodmer/TFT_eSPI) by Bodmer

## Setup & Installation

1. Install the **ESP32** board support package in Arduino IDE.
2. Install the **`TFT_eSPI`** library from the Arduino Library Manager.
3. Configure `TFT_eSPI` (`User_Setup_Select.h` / `User_Setup.h`) to enable the **`GC9A01_DRIVER`** and match your ESP32 SPI pinout (`TFT_MOSI`, `TFT_SCLK`, `TFT_CS`, `TFT_DC`, `TFT_RST`).
4. Open `radar_demo.ino` in Arduino IDE.
5. Select **ESP32 Dev Module** and your COM port, then click **Upload**.

## Customization

You can easily adjust the radar parameters at the top of `radar_demo.ino`:

```cpp
const int CX = 120;         // Screen center X (240x240)
const int CY = 120;         // Screen center Y
const int RADIUS = 110;     // Radar circle radius
const int NUM_ENEMIGOS = 4; // Number of red targets
const int NUM_ALIADOS  = 3; // Number of blue targets
