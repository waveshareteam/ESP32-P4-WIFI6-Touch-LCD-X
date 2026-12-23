<div align="center">
  <h1>ESP32-P4-WIFI6-Touch-LCD-X</h1>
  <p><strong>搭载 7、8 或 10.1 英寸 MIPI-DSI 触摸屏的 ESP32-P4 开发板</strong></p>
  <p><a href="README.md">English</a> | <strong>简体中文</strong></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X/actions/workflows/build.yml"><img alt="构建" src="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X/releases/latest"><img alt="最新版本" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X"></a>
    <a href="LICENSE"><img alt="许可证" src="https://img.shields.io/github/license/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7-8-10.1.htm">🛒 产品</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X/releases/latest">📦 固件</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.net/ESP32-P4-WIFI6-Touch-LCD-X/">📖 文档</a>
  </p>
  <p><img src="docs/images/ESP32-P4-WIFI6-Touch-LCD-X.jpg" alt="ESP32-P4-WIFI6-Touch-LCD-X 开发板" width="500"></p>
</div>

---

## ✨ 概述

ESP32-P4 负责显示、摄像和音频处理，ESP32-C6 通过 SDIO 提供无线连接。即使分辨率相同，也要按实际屏幕尺寸选择固件。

| 功能 | 器件或接口 |
| --- | --- |
| 主控 | ESP32-P4NRW32 |
| 存储器 | 32 MB Flash，32 MB PSRAM |
| LCD-7 · SKU 30738 | 720 × 1280，ILI9881C |
| LCD-8 · SKU 33673 | 800 × 1280，JD9365 |
| LCD-10.1 · SKU 33672 | 800 × 1280，JD9365 |
| 显示与触控 | 双通道 MIPI-DSI，兼容 GT911 的 I²C 触摸驱动 |
| 摄像头与音频 | OV5647、ES8311、ES7210 |
| 无线与存储 | [ESP32-C6 Wi-Fi](docs/p4-c6-hosted-wifi_ZH.md)、microSD |
| 板卡定义 | `waveshare/waveshare_boards` 0.3.9 |

## 📦 快速开始

1. 确认[芯片版本](docs/silicon-revisions_ZH.md)和屏幕尺寸。显示示例默认使用 10.1 英寸屏和 Rev3.x 芯片。
2. 在[发布页](https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X/releases/latest)查找匹配的 `*-combined.zip`。若没有对应的包，请按 [ESP-IDF](examples/esp-idf/README_ZH.md) 或 [Arduino](examples/arduino/README_ZH.md) 说明编译。
3. 解压固件包，运行 `python -m pip install esptool`，用 USB 数据线连接开发板。
4. 将 `PORT` 替换为实际串口，运行 `flash_combined.bat PORT` 或 `./flash_combined.sh PORT`。

恢复出厂演示时，在 [firmware](firmware/) 目录按型号下载文件名带 `FactoryOnly` 的文件。

## 🧪 示例

### ESP-IDF

| 示例 | 功能 |
| --- | --- |
| [01_HowToCreateProject](examples/esp-idf/01_HowToCreateProject/README_ZH.md) | 以空的 `app_main()` 创建工程。 |
| [02_HelloWorld](examples/esp-idf/02_HelloWorld/README_ZH.md) | 打印芯片和 Flash 信息。 |
| [03_i2c_tools](examples/esp-idf/03_i2c_tools/README_ZH.md) | 通过串口控制台检查 I²C 总线。 |
| [04_wifistation](examples/esp-idf/04_wifistation/README_ZH.md) | 通过 ESP32-C6 的 SDIO 链路连接无线接入点。 |
| [05_sdmmc](examples/esp-idf/05_sdmmc/README_ZH.md) | 挂载 microSD 卡，写入、重命名并回读文件。 |
| [06_I2SCodec](examples/esp-idf/06_I2SCodec/README_ZH.md) | 通过 ES8311 播放内置 `canon.pcm`，也可选择回声模式。 |
| [07_Displaycolorbar](examples/esp-idf/07_Displaycolorbar/README_ZH.md) | 用 MIPI-DSI 硬件测试模式生成彩条。 |
| [08_lvgl_demo_v9](examples/esp-idf/08_lvgl_demo_v9/README_ZH.md) | 在触摸屏上运行 LVGL 9 性能测试。 |
| [09_video_lcd_display](examples/esp-idf/09_video_lcd_display/README_ZH.md) | 用 PPA 处理 OV5647 图像并在屏幕上预览。 |
| [10_mp4_player](examples/esp-idf/10_mp4_player/README_ZH.md) | 从 microSD 卡读取 MP4 或 AVI 中的 MJPEG 视频并播放。 |
| [11_esp_brookesia_phone](examples/esp-idf/11_esp_brookesia_phone/README_ZH.md) | 用 LVGL 9 启动 ESP-Brookesia 手机界面。 |
| [12_usb_extend_screen](examples/esp-idf/12_usb_extend_screen/README_ZH.md) | 接收 USB 显示帧，并提供 HID 触控和 USB 音频。 |

### Arduino

| 示例 | 功能 |
| --- | --- |
| [01_HelloWorld](examples/arduino/examples/01_HelloWorld/README_ZH.md) | 用 Arduino GFX 绘制文字。 |
| [02_AsciiTable](examples/arduino/examples/02_AsciiTable/README_ZH.md) | 绘制 ASCII 字符表。 |
| [03_Drawing_board](examples/arduino/examples/03_Drawing_board/README_ZH.md) | 使用多点触控绘画。 |
| [04_LVGLV9_Arduino](examples/arduino/examples/04_LVGLV9_Arduino/README_ZH.md) | 体验 LVGL 控件示例。 |
| [05_GFX_ESPWiFiAnalyzer](examples/arduino/examples/05_GFX_ESPWiFiAnalyzer/README_ZH.md) | 通过 ESP32-C6 扫描附近的无线网络。 |
| [06_Camera_Preview](examples/arduino/examples/06_Camera_Preview/README_ZH.md) | 用 ESP_Video 预览 OV5647 图像。 |
| [07_Camera_ISP_Tuning](examples/arduino/examples/07_Camera_ISP_Tuning/README_ZH.md) | 通过串口调整摄像头参数。 |
| [08_SD_Card](examples/arduino/examples/08_SD_Card/README_ZH.md) | 在 microSD 卡上写入、读取并列出文件。 |
| [09_Audio_Playback](examples/arduino/examples/09_Audio_Playback/README_ZH.md) | 通过 ES8311 播放《致爱丽丝》开头的旋律。 |
| [10_Mic_Record](examples/arduino/examples/10_Mic_Record/README_ZH.md) | 通过 ES7210 采集麦克风信号。 |

[Arduino 设置与配套库](examples/arduino/README_ZH.md) · [出厂工程](examples/factory/README_ZH.md)

## 🛠️ 开发环境

| 框架 | 版本 | 示例数 |
| --- | --- | ---: |
| ESP-IDF | `v6.1.1` | 12 |
| Arduino-ESP32 | `3.3.11` | 10 |

## 📚 资料

- [开发板原理图](hardware/schematic/ESP32-P4-WIFI6-Touch-LCD-X-Schematic.pdf)
- [转接板原理图](hardware/schematic/ESP32-P4-Connect-Adapter-Schematic.pdf)
- [产品页面](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7-8-10.1.htm) · [Wiki](https://docs.waveshare.net/ESP32-P4-WIFI6-Touch-LCD-X/)

## 🤝 支持

请通过[微雪技术支持](https://docs.waveshare.net/ESP32-P4-WIFI6-Touch-LCD-X/Technical-Support/) 提供具体型号、芯片版本、示例或出厂固件名称及日志。

## 📄 许可证

[Apache License 2.0](LICENSE)
