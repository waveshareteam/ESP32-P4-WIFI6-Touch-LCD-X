# 12_usb_extend_screen

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Receive USB display frames and expose HID touch and USB audio.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board and a data cable for the USB OTG port.

## How to Run

From this directory in an ESP-IDF v6.1.1 shell, use the [panel option](../README.md#panel-selection) for 7 or 8 inches. The command below selects 10.1 inches.

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## Expected Result

The host enumerates the device and frames from a compatible sender appear on the LCD.

## Troubleshooting

The sender must provide a full frame starting at (0, 0) for the active resolution. A desktop sender is not included.
