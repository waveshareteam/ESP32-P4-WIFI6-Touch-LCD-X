# 10_Mic_Record

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Capture microphone samples through the ES7210.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board.

## How to Run

Follow the [Arduino setup](../../README.md) for core 3.3.11 and the bundled libraries.

Select **ESP32P4 Dev Module** and upload `10_Mic_Record.ino`.

## Expected Result

The serial monitor shows peak, RMS and a subset of each PCM frame.

## Troubleshooting

The sketch prints samples at 115200 baud and does not save an audio file.
