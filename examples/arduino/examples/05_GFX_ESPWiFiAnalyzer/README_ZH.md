# 05_GFX_ESPWiFiAnalyzer

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 ESP32-C6 扫描附近的无线网络。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板。

## 怎么运行

按 [Arduino 设置说明](../../README_ZH.md) 安装 3.3.11 版开发板包和随附库。

选择 **ESP32P4 Dev Module**，上传 `05_GFX_ESPWiFiAnalyzer.ino`。

## 预期现象

屏幕显示网络名称、信号强度和信道占用情况。

## 常见问题

扫描需要[兼容的 C6 固件](../../../../docs/p4-c6-hosted-wifi_ZH.md)。
