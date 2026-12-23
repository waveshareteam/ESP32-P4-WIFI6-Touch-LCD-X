# 10_mp4_player

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Play MJPEG video from an MP4 or AVI file on microSD.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board with a spare FAT32 microSD card.

## How to Run

From this directory in an ESP-IDF v6.1.1 shell, use the [panel option](../README.md#panel-selection) for 7 or 8 inches. The command below selects 10.1 inches. Copy `test_video.mp4` to the card root or change **Video File Name** in menuconfig.

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## Expected Result

The display plays the video and the speaker plays supported audio tracks.

## Troubleshooting

H.264 and H.265 streams cannot be decoded by this example. Use the [conversion commands](../README.md#media-files) for your panel.
