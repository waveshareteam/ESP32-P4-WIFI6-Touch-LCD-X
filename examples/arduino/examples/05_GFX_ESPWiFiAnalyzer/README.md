# 05_GFX_ESPWiFiAnalyzer

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Scan nearby Wi-Fi networks via the ESP32-C6.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board.

## How to Run

Follow the [Arduino setup](../../README.md) for core 3.3.11 and the bundled libraries.

Select **ESP32P4 Dev Module** and upload `05_GFX_ESPWiFiAnalyzer.ino`.

## Expected Result

The panel shows network names, signal strengths and channel usage.

## Troubleshooting

Scanning requires [compatible C6 firmware](../../../../docs/p4-c6-hosted-wifi.md).
