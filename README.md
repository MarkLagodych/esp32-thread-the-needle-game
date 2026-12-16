# Thread The Needle Game for ESP32

This is a game where you need to carefully fly the hero through the level without touching
the pillars.

![logo](./docs/logo.jpg)
![gameplay](./docs/gameplay.jpg)
![game-over](./docs/game-over.jpg)
![setup](./docs/setup.jpg)

Also, [watch the demo](https://youtu.be/l6d6p6Wm1m8).

## Hardware

Components / connections:
- Microcontroller board: Wemos D1 R32 with ESP32
- Display: SSD1306 OLED 128x64 I²C
  + Vcc ↔ 3.3V
  + GND ↔ GND
  + SDA ↔ SDA (GPIO 21)
  + SCL ↔ SCL (GPIO 22)
- Potentiometer joystick
  + Vcc ↔ 3.3V
  + GND ↔ GND
  + Axis X ↔ ADC 1 channel 3 (GPIO 39)

## Build

Built with ESP-IDF VSCode extension v6.1.1.
