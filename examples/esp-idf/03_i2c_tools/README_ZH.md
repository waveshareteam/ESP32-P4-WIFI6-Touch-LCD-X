# 03_i2c_tools

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过串口控制台检查 I²C 总线。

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

在 `i2c-tools>` 后输入 `i2cdetect` 查看应答地址。

## 常见问题

初始使用 I²C0 和 100 kHz。输入 `i2cconfig` 更换总线，输入 `help` 列出命令。
