# 11_esp_brookesia_phone

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Launch the ESP-Brookesia phone interface with LVGL 9.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board.

## How to Run

From this directory in an ESP-IDF v6.1.1 shell, use the [panel option](../README.md#panel-selection) for 7 or 8 inches. The command below selects 10.1 inches.

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## Expected Result

The portrait home screen responds to touch.

## Troubleshooting

The stylesheet follows the panel width. Regenerate the board configuration when changing screens.
