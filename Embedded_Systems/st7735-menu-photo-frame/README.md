# ESP32-S3 SuperMini 1.8" ST7735 Digital Photo Frame

![MCU](https://img.shields.io/badge/MCU-ESP32--S3%20SuperMini-blue?style=flat-square)
![Display](https://img.shields.io/badge/Display-1.8%22%20ST7735%20(160x128)-orange?style=flat-square)
![Framework](https://img.shields.io/badge/Firmware-Arduino%20%2F%20Adafruit__ST7735-00979D?style=flat-square)
![Asset Pipeline](https://img.shields.io/badge/Images-RGB565%20Byte--Swapped-success?style=flat-square)

A menu-driven digital photo frame built around an **ESP32-S3 SuperMini** and a **1.8" ST7735 TFT** (`160x128` landscape). It uses state-based rendering, partial-region redraws when scrolling the menu to avoid full-screen flicker, and software PWM backlight stepping.

> [!IMPORTANT]
> Initialize the 1.8" ST7735 display with `INITR_BLACKTAB` and landscape rotation `1` (`160x128`) so the internal RAM window aligns cleanly without right- or bottom-edge clipping or color mismatches.

---

## Folder Structure

```text
esp32s3-st7735-photo-frame/
├── README.md
├── .gitignore
├── firmware/
│   └── photo_frame/
│       ├── photo_frame.ino
│       ├── frame1.h
│       ├── frame2.h
│       └── frame3.h
└── tools/
    └── batch_convert.py
