# ESP32-P4 芯片修订版

[English](silicon-revisions.md)

在 ESP-IDF 中，3.0 以前的 ESP32-P4 与 3.0 及以上修订版属于两个独立的构建
目标，同一个二进制文件不能同时支持两组芯片。本仓库所有第一方 ESP-IDF 示例
及其 CI 矩阵默认使用当前 ESP32-P4-WIFI6-Touch-LCD-X 开发板对应的 `rev3_x`
配置。


用 `esptool --chip esp32p4 --port PORT chip-id` 检查芯片版本。芯片和屏幕分别选择，两个芯片组的固件不能混用。

| ESP32-P4 | sdkconfig | DSI PLL |
| --- | --- | --- |
| Rev3.x | `CONFIG_ESP32P4_REV_MIN_300=y` | XTAL |
| Rev1.x | `CONFIG_ESP32P4_SELECTS_REV_LESS_V3=y`, `CONFIG_ESP32P4_REV_MIN_100=y` | PLL_F20M |

Rev1.3 请使用新的工程副本，先[选择屏幕](../examples/esp-idf/README_ZH.md#屏幕选择)，再从示例目录运行以下命令。

```sh
idf.py -B build-rev1_3 -DSDKCONFIG=build-rev1_3/sdkconfig -DSDKCONFIG_DEFAULTS="sdkconfig.defaults;components/gen_bmgr_codes/board_manager.defaults;../../common/revisions/rev1_3.defaults" build
```

出厂工程请在[出厂构建命令](../examples/factory/README_ZH.md)的样式配置后追加 `;sdkconfig.defaults.rev1_3`。该配置将 PSRAM 改为 200 MHz 并关闭 ISP 流水线控制器。Arduino 和 [Windows 固件助手](ci-artifacts_ZH.md)使用 Rev3.x。
