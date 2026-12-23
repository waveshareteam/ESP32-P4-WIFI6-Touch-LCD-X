# 09_video_lcd_display

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 PPA 处理 OV5647 图像并在屏幕上预览。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板和 OV5647 摄像头。

## 怎么运行

在 ESP-IDF v6.1.1 环境中进入本目录，7 或 8 英寸请使用[对应选屏参数](../README_ZH.md#屏幕选择)。以下命令默认选择 10.1 英寸。

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## 预期现象

屏幕实时显示摄像头采集的 RGB565 图像。

## 常见问题

默认传感器模式为 OV5647 RAW8，分辨率 800 × 1280。图像宽于当前屏幕时会裁切。
