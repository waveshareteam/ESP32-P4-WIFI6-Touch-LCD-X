# 09_Audio_Playback

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 ES8311 播放《致爱丽丝》开头的旋律。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板和扬声器。

## 怎么运行

按 [Arduino 设置说明](../../README_ZH.md) 安装 3.3.11 版开发板包和随附库。

选择 **ESP32P4 Dev Module**，上传 `09_Audio_Playback.ino`。

## 预期现象

扬声器播放一段合成旋律。

## 常见问题

编解码器或 I²S 初始化失败时无法开始播放。
