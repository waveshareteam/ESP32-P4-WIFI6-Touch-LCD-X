# 06_Camera_Preview

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 ESP_Video 预览 OV5647 图像。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板和 OV5647 摄像头。

## 怎么运行

按 [Arduino 设置说明](../../README_ZH.md) 安装 3.3.11 版开发板包和随附库。

选择 **ESP32P4 Dev Module**，上传 `06_Camera_Preview.ino`。

## 预期现象

启动文字被实时画面替换。

## 常见问题

若初始化失败，请在串口查看 SCCB 和采集设备的报错。
