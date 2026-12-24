# ESP32-C6 Hosted Wi-Fi Compatibility

[简体中文](p4-c6-hosted-wifi_ZH.md)

The ESP32-P4 has no built-in Wi-Fi or Bluetooth radio. On the
ESP32-P4-WIFI6-Touch-LCD-X boards an ESP32-C6-MINI-1U-H8 module provides
2.4 GHz Wi-Fi 6 and Bluetooth 5 (LE) over SDIO using the Espressif hosted
networking stack.

## Example Dependencies

[`examples/esp-idf/04_wifistation`](../examples/esp-idf/04_wifistation/)
declares the hosted-stack component ranges used by this repository:

| Component | ESP-IDF v6.1.1 |
| --- | --- |
| `espressif/esp_wifi_remote` | `>=1.6,<2.0` |
| `espressif/esp_hosted` | `>=2.12,<3.0` |

The factory project uses the same ranges. Keep compatible hosted firmware on the C6. This repository contains only the P4 application images. Recheck the two endpoints together after changing either side.
