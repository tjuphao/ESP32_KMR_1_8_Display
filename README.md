# ESP32 with KMR-1.8 SPI TFT Display

A minimal PlatformIO example that drives a KMR-1.8 SPI TFT display (ST7735, 128×160) from an ACEBOTT ESP32 Max V3.0 controller board (QA019), using the Adafruit GFX and ST7735 libraries.

![KMR-1.8 SPI display wired to an ACEBOTT ESP32 Max V3.0 board](documents/ESP32_KMR_1_8_Display.png)

## Hardware

- ACEBOTT ESP32 Max V3.0 controller board (QA019)
- KMR-1.8 SPI TFT display, 128×160, ST7735 driver
- Jumper wires
- Resistor of about 15 Ω for the backlight (recommended)

## Wiring

| Display pin | ESP32 pin | Purpose | Notes |
|-------------|-----------|---------|-------|
| VCC | 3.3V | Power | |
| GND | GND | Ground | |
| SCL | GPIO 22 | SPI clock | `TFT_SCLK` |
| SDA | GPIO 21 | SPI data (MOSI) | `TFT_MOSI` |
| CS | GPIO 5 | Chip select | `TFT_CS` |
| A0 | GPIO 4 | Data/command | `TFT_DC` |
| RST | GPIO 2 | Reset | `TFT_RST` |
| LED+ | 5V / VIN | Backlight power | Preferably through a resistor of about 15 Ω |
| LED- | GND | Backlight ground | |

Although the display labels its pins SCL and SDA, it uses SPI, not I2C.

To use different GPIOs, change the `#define TFT_...` lines at the top of [src/st7735_minimal_example.cpp](src/st7735_minimal_example.cpp). The sketch uses software SPI, so the clock and data pins can be moved too.

## Build and upload

1. Install [PlatformIO](https://platformio.org/).
2. Clone this repository and open the folder in PlatformIO:

   ```sh
   git clone https://github.com/tjuphao/ESP32_KMR_1_8_Display.git
   cd ESP32_KMR_1_8_Display
   ```

3. Connect the board over USB, then build and upload:

   ```sh
   pio run --target upload
   ```

4. Optionally, open the serial monitor (115200 baud):

   ```sh
   pio device monitor
   ```

PlatformIO downloads the required libraries on the first build.

## What it shows

At startup, the sketch displays a block of text followed by a text size and color test. It then runs a continuous fireworks animation.

More graphics tests (lines, rectangles, circles, triangles and media buttons) are included but disabled. To run them, change `#if 0` to `#if 1` in `setup()`.

## Troubleshooting

- **Screen stays dark:** check the LED+ and LED- backlight wiring.
- **Backlight is on but nothing is drawn:** check the CS, A0, RST, SCL and SDA connections.
- **Wrong colors or stray pixels at the edges:** ST7735 modules come in several variants. Try `INITR_GREENTAB` or `INITR_REDTAB` instead of `INITR_BLACKTAB` in `tft.initR()`.
