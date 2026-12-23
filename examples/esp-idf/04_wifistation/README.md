# 04_wifistation

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Connect to a Wi-Fi access point via the ESP32-C6 SDIO link.

## Hardware Required

An ESP32-P4-WIFI6-Touch-LCD-X board and a 2.4 GHz access point.

## How to Run

From this directory in an ESP-IDF v6.1.1 shell, run the commands below. Set **WiFi SSID** and **WiFi Password** under **Example Configuration**.

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

The serial log shows the assigned IP address or connection retries.

## Troubleshooting

Use [compatible C6 firmware](../../../docs/p4-c6-hosted-wifi.md). Remove passwords from serial logs before sharing them.
