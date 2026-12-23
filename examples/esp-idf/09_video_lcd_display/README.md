# 09_video_lcd_display

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Preview OV5647 camera frames on the LCD using the PPA.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board with the OV5647 camera.

## How to Run

From this directory in an ESP-IDF v6.1.1 shell, use the [panel option](../README.md#panel-selection) for 7 or 8 inches. The command below selects 10.1 inches.

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## Expected Result

The panel shows live RGB565 frames from the camera.

## Troubleshooting

Check the width and height in the serial log to see which OV5647 mode the driver selected. The preview crops frames wider than the active panel.
