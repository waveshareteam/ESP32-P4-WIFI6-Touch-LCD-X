# Arduino

[English](README.md) | [简体中文](README_ZH.md)

Install Arduino-ESP32 3.3.11. Set the sketchbook directory to `examples/arduino` or copy the contents of [libraries](libraries/) into your sketchbook libraries folder, including `lv_conf.h`. Select **ESP32P4 Dev Module** in Arduino IDE.

| Tools | Rev3.x |
| --- | --- |
| Chip Variant | v3.00 or newer |
| PSRAM | Enabled |
| Flash Size | 32MB (256Mb) |
| Partition Scheme | 32M Flash (13MB APP/6.75MB SPIFFS) |

## Selecting the panel

For sketches 01–07 set `LCD_X_DISPLAY_VARIANT` in [displays_config.h](libraries/board_config/displays_config.h) to `LCD_X_DISPLAY_7`, `LCD_X_DISPLAY_8` or `LCD_X_DISPLAY_10_1` (default). In the CLI use 7, 8 or 101 respectively. Run this example from the repository root.

```sh
arduino-cli compile --fqbn esp32:esp32:esp32p4:ChipVariant=postv3,PSRAM=enabled,FlashSize=32M,FlashMode=qio,FlashFreq=80,PartitionScheme=app13M_data7M_32MB,UploadMode=default,UploadSpeed=921600 \
  --libraries examples/arduino/libraries --build-property compiler.cpp.extra_flags=-DLCD_X_DISPLAY_VARIANT=7 \
  examples/arduino/examples/01_HelloWorld
```

[lcd_x_pins.h](libraries/board_config/lcd_x_pins.h) maps the shared board definition to native Arduino drivers. Arduino GFX retains its panel command tables. The touch driver polls I²C addresses `0x5D` and `0x14` without driving touch reset or interrupt pins. The audio sketches use Wire at 100 kHz and I²S0.

[Browse sketches](examples/) · [Hosted Wi-Fi](../../docs/p4-c6-hosted-wifi.md)
