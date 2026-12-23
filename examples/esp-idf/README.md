# ESP-IDF

[English](README.md) | [简体中文](README_ZH.md)

Use ESP-IDF v6.1.1 for esp32p4. Start from the example directory with a fresh build directory and sdkconfig. Each example uses `waveshare/waveshare_boards` 0.3.9. Keep [common](../common/) beside `esp-idf` for the display and audio adapters.

## Panel selection

Install `esp-bmgr-assist` in the active IDF environment. Run **one** command from the table, then `idf.py build flash monitor`. For examples 01–06 use the base board, regardless of panel size.

| Screen | Command |
| --- | --- |
| 7″ ILI9881C | `idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x -a lcd_7_dsi_touch_a` |
| 8″ JD9365 | `idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x -a lcd_8_dsi_touch_a` |
| 10.1″ JD9365 | `idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x` |

Changing screens replaces the generated board files. Start from a clean project copy when switching screens or [silicon revisions](../../docs/silicon-revisions.md). For the factory project also select its [landscape stylesheet](../factory/).

## Media files

For example 10, encode MJPEG and AAC in an MP4 container. Use 720 × 1280 for the 7-inch panel and 800 × 1280 for the other panels.

```sh
ffmpeg -i input.mp4 -c:v mjpeg -q:v 6 -vf scale=720:1280 -r 20 -c:a aac test_video.mp4
```

[Example list](../../README.md#-examples) · [Component notes](../../docs/components.md)
