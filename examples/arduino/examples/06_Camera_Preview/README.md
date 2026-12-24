# 06_Camera_Preview

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Preview the OV5647 camera with ESP_Video.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board with the OV5647 camera.

## How to Run

Follow the [Arduino setup](../../README.md) for core 3.3.11 and the bundled libraries.

Select **ESP32P4 Dev Module** and upload `06_Camera_Preview.ino`.

## Expected Result

The live camera image replaces the startup text.

## Troubleshooting

Check the SCCB and capture messages on the serial monitor if initialization fails.
