# 01_HowToCreateProject

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Start with an empty `app_main()`.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board.

## How to Run

From this directory in an ESP-IDF v6.1.1 shell, run the commands below.

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## Expected Result

Boot messages appear, then the main task returns.

## Troubleshooting

The program prints no application messages.
