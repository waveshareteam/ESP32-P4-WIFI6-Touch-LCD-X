# 02_HelloWorld

[English](README.md) | [简体中文](README_ZH.md)

## 功能

打印芯片和 Flash 信息。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板。

## 怎么运行

在 ESP-IDF v6.1.1 环境中进入本目录执行以下命令。

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## 预期现象

串口显示 Hello world、核心数和重启倒计时。

## 常见问题

十秒后自动重启是程序设定的行为。
