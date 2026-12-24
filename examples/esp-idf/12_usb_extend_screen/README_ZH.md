# 12_usb_extend_screen

[English](README.md) | [简体中文](README_ZH.md)

## 功能

接收 USB 显示帧，并提供 HID 触控和 USB 音频。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板和连接 USB OTG 端口的数据线。

## 怎么运行

在 ESP-IDF v6.1.1 环境中进入本目录，7 或 8 英寸请使用[对应选屏参数](../README_ZH.md#屏幕选择)。以下命令默认选择 10.1 英寸。

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## 预期现象

主机识别 USB 设备，屏幕显示兼容发送程序传入的图像。

## 常见问题

发送端须按当前分辨率从 (0, 0) 发送整帧。仓库未附带桌面发送程序。
