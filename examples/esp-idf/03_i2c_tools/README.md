# 03_i2c_tools

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Inspect the I²C bus in an interactive console.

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

Type `i2cdetect` at the `i2c-tools>` prompt to see responding addresses.

## Troubleshooting

The console starts on I²C0 at 100 kHz. Use `i2cconfig` to change the bus and `help` to list commands.
