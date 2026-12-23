# ESP32-C6 Hosted Wi-Fi 兼容性说明

[English](p4-c6-hosted-wifi.md)

ESP32-P4 没有内置 Wi-Fi 或蓝牙射频。在 ESP32-P4-WIFI6-Touch-LCD-X 系列开发板上，
ESP32-C6-MINI-1U-H8 模块通过 SDIO 使用乐鑫 Hosted 网络协议栈提供 2.4 GHz Wi-Fi 6
和 Bluetooth 5（LE）。

## 示例依赖

[`examples/esp-idf/04_wifistation`](../examples/esp-idf/04_wifistation/)
声明了本仓库使用的 Hosted 协议栈组件版本范围：

| 组件 | ESP-IDF v6.1.1 |
| --- | --- |
| `espressif/esp_wifi_remote` | `>=1.6,<2.0` |
| `espressif/esp_hosted` | `>=2.12,<3.0` |

出厂工程使用相同的版本范围。C6 需运行兼容的 Hosted 固件，仓库中的固件仅用于 P4。更换任一端后须重新验证双方的兼容性。
