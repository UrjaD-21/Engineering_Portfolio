# ESP32-S3 SuperMini 1.8" ST7735 Digital Photo Frame

[![MCU](https://img.shields.io/badge/MCU-ESP32--S3%20SuperMini-blue?style=flat-square)](YOUR_AMAZON_ASSOCIATE_LINK_FOR_ESP32_S3)
[![Display](https://img.shields.io/badge/Display-1.8%22%20ST7735%20(160x128)-orange?style=flat-square)](YOUR_AMAZON_ASSOCIATE_LINK_FOR_ST7735)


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
