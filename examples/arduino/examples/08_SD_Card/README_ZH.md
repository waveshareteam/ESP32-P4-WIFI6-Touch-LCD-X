# 08_SD_Card

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 microSD 卡上写入、读取并列出文件。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板和一张备用 FAT32 microSD 卡。

## 怎么运行

按 [Arduino 设置说明](../../README_ZH.md) 安装 3.3.11 版开发板包和随附库。

选择 **ESP32P4 Dev Module**，上传 `08_SD_Card.ino`。

## 预期现象

串口显示卡容量及 `/hello_lcd_x.txt` 的内容。

## 常见问题

示例使用单线 SD_MMC 模式写入该文件，请先备份同名文件。
