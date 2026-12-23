# 09_Audio_Playback

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Play the opening of Für Elise through the ES8311.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board with a speaker.

## How to Run

Follow the [Arduino setup](../../README.md) for core 3.3.11 and the bundled libraries.

Select **ESP32P4 Dev Module** and upload `09_Audio_Playback.ino`.

## Expected Result

The speaker plays a sequence of synthesized notes.

## Troubleshooting

Playback stops at initialization if the codec or I²S setup fails.
