# Arduino

[English](README.md) | [简体中文](README_ZH.md)

安装 Arduino-ESP32 3.3.11，将项目文件夹设置为 `examples/arduino`，或把 [libraries](libraries/) 下的全部内容连同 `lv_conf.h` 复制到项目库目录。在 Arduino IDE 中选择 **ESP32P4 Dev Module**。

| Tools | Rev3.x |
| --- | --- |
| Chip Variant | v3.00 or newer |
| PSRAM | Enabled |
| Flash Size | 32MB (256Mb) |
| Partition Scheme | 32M Flash (13MB APP/6.75MB SPIFFS) |

## 选择屏幕

运行 01–07 时，将 [displays_config.h](libraries/board_config/displays_config.h) 中的 `LCD_X_DISPLAY_VARIANT` 设为 `LCD_X_DISPLAY_7`、`LCD_X_DISPLAY_8` 或默认的 `LCD_X_DISPLAY_10_1`。命令行对应参数为 7、8 或 101。可从仓库根目录执行以下示例。

```sh
arduino-cli compile --fqbn esp32:esp32:esp32p4:ChipVariant=postv3,PSRAM=enabled,FlashSize=32M,FlashMode=qio,FlashFreq=80,PartitionScheme=app13M_data7M_32MB,UploadMode=default,UploadSpeed=921600 \
  --libraries examples/arduino/libraries --build-property compiler.cpp.extra_flags=-DLCD_X_DISPLAY_VARIANT=7 \
  examples/arduino/examples/01_HelloWorld
```

[lcd_x_pins.h](libraries/board_config/lcd_x_pins.h) 将共享板卡引脚映射到 Arduino 原生驱动。Arduino GFX 保留各屏的初始化指令。触摸驱动按顺序探测 `0x5D` 和 `0x14`，轮询读取，不驱动触摸复位和中断引脚。音频草图使用 100 kHz 的 Wire 和 I²S0。

[浏览草图](examples/) · [Hosted Wi-Fi](../../docs/p4-c6-hosted-wifi_ZH.md)
