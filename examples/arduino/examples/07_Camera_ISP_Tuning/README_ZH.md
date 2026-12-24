# 07_Camera_ISP_Tuning

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过串口调整摄像头参数。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板和 OV5647 摄像头。

## 怎么运行

按 [Arduino 设置说明](../../README_ZH.md) 安装 3.3.11 版开发板包和随附库。

选择 **ESP32P4 Dev Module**，上传 `07_Camera_ISP_Tuning.ino`。

## 预期现象

发送 `s` 查看参数，或发送 `h 1` 开启水平镜像。

## 常见问题

每条命令末尾需发送换行符。
