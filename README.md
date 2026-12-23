<div align="center">
  <h1>ESP32-P4-WIFI6-Touch-LCD-X</h1>
  <p><strong>ESP32-P4 development boards with 7, 8 or 10.1-inch MIPI-DSI touch displays</strong></p>
  <p><strong>English</strong> | <a href="README_ZH.md">简体中文</a></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X/actions/workflows/build.yml"><img alt="Build" src="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X/releases/latest"><img alt="Latest Release" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X"></a>
    <a href="LICENSE"><img alt="License" src="https://img.shields.io/github/license/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7-8-10.1.htm">🛒 Product</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X/releases/latest">📦 Firmware</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.com/ESP32-P4-WIFI6-Touch-LCD-X">📖 Documentation</a>
  </p>
  <p><img src="docs/images/ESP32-P4-WIFI6-Touch-LCD-X.jpg" alt="ESP32-P4-WIFI6-Touch-LCD-X development board" width="500"></p>
</div>

---

## ✨ Overview

The ESP32-P4 drives the display, camera and audio while an ESP32-C6 provides wireless connectivity over SDIO. Choose the firmware for the exact screen size, even when two panels share a resolution.

| Feature | Device or interface |
| --- | --- |
| MCU | ESP32-P4NRW32 |
| Memory | 32 MB Flash, 32 MB PSRAM |
| LCD-7 · SKU 30738 | 720 × 1280, ILI9881C |
| LCD-8 · SKU 33673 | 800 × 1280, JD9365 |
| LCD-10.1 · SKU 33672 | 800 × 1280, JD9365 |
| Display and touch | Two-lane MIPI-DSI, GT911-compatible I²C touch driver |
| Camera and audio | OV5647, ES8311, ES7210 |
| Wireless and storage | [ESP32-C6 Wi-Fi](docs/p4-c6-hosted-wifi.md), microSD |
| Board definition | `waveshare/waveshare_boards` 0.3.9 |

## 📦 Quick Start

1. Check your [silicon revision](docs/silicon-revisions.md) and screen size. Display examples default to 10.1 inches and Rev3.x.
2. Check the [release assets](https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X/releases/latest) for a matching `*-combined.zip`. If unavailable, build from the [ESP-IDF](examples/esp-idf/) or [Arduino](examples/arduino/) instructions below.
3. Extract the archive, install esptool with `python -m pip install esptool` and connect the board by USB.
4. Run `flash_combined.bat PORT` or `./flash_combined.sh PORT`, replacing `PORT` with the serial port.

To restore the factory demo, download the `FactoryOnly` file for your model from [firmware](firmware/).

## 🧪 Examples

### ESP-IDF

| Example | Function |
| --- | --- |
| [01_HowToCreateProject](examples/esp-idf/01_HowToCreateProject/) | Start with an empty `app_main()`. |
| [02_HelloWorld](examples/esp-idf/02_HelloWorld/) | Print chip and flash information. |
| [03_i2c_tools](examples/esp-idf/03_i2c_tools/) | Inspect the I²C bus in an interactive console. |
| [04_wifistation](examples/esp-idf/04_wifistation/) | Connect to a Wi-Fi access point via the ESP32-C6 SDIO link. |
| [05_sdmmc](examples/esp-idf/05_sdmmc/) | Mount a microSD card, write and rename files, then read them back. |
| [06_I2SCodec](examples/esp-idf/06_I2SCodec/) | Play the embedded `canon.pcm` sample through the ES8311 or select echo mode. |
| [07_Displaycolorbar](examples/esp-idf/07_Displaycolorbar/) | Generate a hardware color bar pattern on the MIPI-DSI panel. |
| [08_lvgl_demo_v9](examples/esp-idf/08_lvgl_demo_v9/) | Run the LVGL 9 benchmark on the touch display. |
| [09_video_lcd_display](examples/esp-idf/09_video_lcd_display/) | Preview OV5647 camera frames on the LCD using the PPA. |
| [10_mp4_player](examples/esp-idf/10_mp4_player/) | Play MJPEG video from an MP4 or AVI file on microSD. |
| [11_esp_brookesia_phone](examples/esp-idf/11_esp_brookesia_phone/) | Launch the ESP-Brookesia phone interface with LVGL 9. |
| [12_usb_extend_screen](examples/esp-idf/12_usb_extend_screen/) | Receive USB display frames and expose HID touch and USB audio. |

### Arduino

| Example | Function |
| --- | --- |
| [01_HelloWorld](examples/arduino/examples/01_HelloWorld/) | Draw text with Arduino GFX. |
| [02_AsciiTable](examples/arduino/examples/02_AsciiTable/) | Draw an ASCII character grid. |
| [03_Drawing_board](examples/arduino/examples/03_Drawing_board/) | Draw using multiple touch points. |
| [04_LVGLV9_Arduino](examples/arduino/examples/04_LVGLV9_Arduino/) | Explore the LVGL widgets demo. |
| [05_GFX_ESPWiFiAnalyzer](examples/arduino/examples/05_GFX_ESPWiFiAnalyzer/) | Scan nearby Wi-Fi networks via the ESP32-C6. |
| [06_Camera_Preview](examples/arduino/examples/06_Camera_Preview/) | Preview the OV5647 camera with ESP_Video. |
| [07_Camera_ISP_Tuning](examples/arduino/examples/07_Camera_ISP_Tuning/) | Adjust camera parameters over the serial console. |
| [08_SD_Card](examples/arduino/examples/08_SD_Card/) | Write, read and list files on microSD. |
| [09_Audio_Playback](examples/arduino/examples/09_Audio_Playback/) | Play the opening of Für Elise through the ES8311. |
| [10_Mic_Record](examples/arduino/examples/10_Mic_Record/) | Capture microphone samples through the ES7210. |

[Arduino setup and libraries](examples/arduino/) · [Factory project](examples/factory/)

## 🛠️ Development Environment

| Framework | Version | Examples |
| --- | --- | ---: |
| ESP-IDF | `v6.1.1` | 12 |
| Arduino-ESP32 | `3.3.11` | 10 |

## 📚 Resources

- [Board schematic](hardware/schematic/ESP32-P4-WIFI6-Touch-LCD-X-Schematic.pdf)
- [Adapter schematic](hardware/schematic/ESP32-P4-Connect-Adapter-Schematic.pdf)
- [Product page](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-7-8-10.1.htm) · [Wiki](https://docs.waveshare.com/ESP32-P4-WIFI6-Touch-LCD-X)

## 🤝 Support

- [Report an issue](https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-X/issues) with the model, silicon revision, example or factory image, and logs.
- [Waveshare technical support](https://service.waveshare.com/)

## 📄 License

[Apache License 2.0](LICENSE)
