# 04_wifistation

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 ESP32-C6 的 SDIO 链路连接无线接入点。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板和 2.4 GHz 无线接入点。

## 怎么运行

在 ESP-IDF v6.1.1 环境中进入本目录执行以下命令。在 **Example Configuration** 中填写 **WiFi SSID** 和 **WiFi Password**。

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py menuconfig
idf.py build flash monitor
```

## 预期现象

串口打印获取的 IP 地址或重试信息。

## 常见问题

使用[兼容的 C6 固件](../../../docs/p4-c6-hosted-wifi_ZH.md)。分享串口日志前请抹去密码。
