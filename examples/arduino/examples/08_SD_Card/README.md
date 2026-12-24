# 08_SD_Card

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Write, read and list files on microSD.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board with a spare FAT32 microSD card.

## How to Run

Follow the [Arduino setup](../../README.md) for core 3.3.11 and the bundled libraries.

Select **ESP32P4 Dev Module** and upload `08_SD_Card.ino`.

## Expected Result

The serial monitor shows card capacity and the contents of `/hello_lcd_x.txt`.

## Troubleshooting

The sketch opens this file for writing in one-bit SD_MMC mode. Back up any existing file first.
