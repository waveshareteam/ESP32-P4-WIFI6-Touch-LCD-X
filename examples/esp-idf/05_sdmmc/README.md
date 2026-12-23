# 05_sdmmc

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Mount a microSD card, write and rename files, then read them back.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board with a spare FAT32 microSD card.

## How to Run

From this directory in an ESP-IDF v6.1.1 shell, run the commands below.

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## Expected Result

The monitor shows card information, file contents and the unmount message.

## Troubleshooting

Use a spare card. The example replaces `foo.txt` and `nihao.txt`, and enabling either format option can erase data.
