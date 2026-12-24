# 10_mp4_player

[English](README.md) | [简体中文](README_ZH.md)

## 功能

从 microSD 卡读取 MP4 或 AVI 中的 MJPEG 视频并播放。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板和一张备用 FAT32 microSD 卡。

## 怎么运行

在 ESP-IDF v6.1.1 环境中进入本目录，7 或 8 英寸请使用[对应选屏参数](../README_ZH.md#屏幕选择)。以下命令默认选择 10.1 英寸。将 `test_video.mp4` 放在卡根目录，或通过 menuconfig 修改 **Video File Name**。

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## 预期现象

屏幕播放视频，扬声器播放受支持的音轨。

## 常见问题

本例无法解码 H.264 或 H.265。可按屏幕尺寸使用[转换命令](../README_ZH.md#媒体文件)。
