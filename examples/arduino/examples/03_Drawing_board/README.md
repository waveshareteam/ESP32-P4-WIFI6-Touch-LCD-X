# 03_Drawing_board

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Draw using multiple touch points.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board.

## How to Run

Follow the [Arduino setup](../../README.md) for core 3.3.11 and the bundled libraries.

Select **ESP32P4 Dev Module** and upload `03_Drawing_board.ino`.

## Expected Result

Finger movements leave blue dots on a white canvas.

## Troubleshooting

When the GT911 probe fails, the canvas still appears but touch input is disabled.
