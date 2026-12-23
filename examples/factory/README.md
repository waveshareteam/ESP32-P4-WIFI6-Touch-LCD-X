# ESP-Brookesia

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Run the factory desktop with drawing, calculator, camera, music, AVI playback, settings and Xiaozhi voice control. See the [application and partition guide](GUIDE.md).

## Hardware Required

ESP32-P4-WIFI6-Touch-LCD-X with its matching screen. VideoPlayer reads MJPEG AVI files from `/sdcard/avi`, while MusicPlayer uses the included SPIFFS tracks.

## How to Run

Use ESP-IDF v6.1.1 in this directory. Select exactly one [panel command](../esp-idf/README.md#panel-selection) and the matching stylesheet below, starting from a fresh project copy.

| LCD | Board Manager | SDKCONFIG_DEFAULTS | UI |
| --- | --- | --- | --- |
| 7″ | `-a lcd_7_dsi_touch_a` | `sdkconfig.defaults.lcd-7` | 1280 × 720 |
| 8″ | `-a lcd_8_dsi_touch_a` | `sdkconfig.defaults.lcd-8` | 1280 × 800 |
| 10.1″ | `esp32_p4_wifi6_touch_lcd_x` | `sdkconfig.defaults.lcd-10-1` | 1280 × 800 |

```sh
python -m pip install --upgrade esp-bmgr-assist
# 7″
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x -a lcd_7_dsi_touch_a
idf.py -DSDKCONFIG_DEFAULTS="sdkconfig.defaults;components/gen_bmgr_codes/board_manager.defaults;sdkconfig.defaults.lcd-7" build flash monitor
```

## Expected Result

The screen rotates 270° into landscape and shows the phone desktop. Open Settings to connect the [ESP32-C6](../../docs/p4-c6-hosted-wifi.md) before starting AIChats.

## Troubleshooting

Use a full flash after changing the speech model, partitions or SPIFFS resources. For Rev1.x follow the [silicon profile](../../docs/silicon-revisions.md) and use the correct [factory image](../../firmware/) when restoring a board.
