# 06_I2SCodec

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Play the embedded `canon.pcm` sample through the ES8311 or select echo mode.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board with a speaker.

## How to Run

From this directory in an ESP-IDF v6.1.1 shell, run the commands below.

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## Expected Result

In the default music mode, the speaker repeats the PCM recording.

## Troubleshooting

Select music or echo in **Example Configuration** with `idf.py menuconfig`. The demo uses I²S0 at 16 kHz and MCLK at 384 times the sample rate.
