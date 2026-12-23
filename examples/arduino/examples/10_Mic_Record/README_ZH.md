# 10_Mic_Record

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 ES7210 采集麦克风信号。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板。

## 怎么运行

按 [Arduino 设置说明](../../README_ZH.md) 安装 3.3.11 版开发板包和随附库。

选择 **ESP32P4 Dev Module**，上传 `10_Mic_Record.ino`。

## 预期现象

串口输出峰值、均方根和每帧的部分 PCM 样本。

## 常见问题

示例以 115200 波特率打印采样值，不会保存音频文件。
