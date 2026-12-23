# 07_Displaycolorbar

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 MIPI-DSI 硬件测试模式生成彩条。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板。

## 怎么运行

在 ESP-IDF v6.1.1 环境中进入本目录，7 或 8 英寸请使用[对应选屏参数](../README_ZH.md#屏幕选择)。以下命令默认选择 10.1 英寸。

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## 预期现象

背光点亮，屏幕显示竖向彩条。

## 常见问题

8 英寸和 10.1 英寸屏幕分辨率相同，初始化序列不同，请分别选屏。
