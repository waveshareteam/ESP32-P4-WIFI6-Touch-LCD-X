# 固件

[English](README.md) | [简体中文](README_ZH.md)

请选择与开发板型号对应的目录，下载出厂固件并查看烧录说明。各型号使用独立镜像，请按开发板的屏幕尺寸选择固件。

| 型号 | ESP32-P4 最低版本 | 固件与烧录说明 |
| --- | --- | --- |
| ESP32-P4-WIFI6-Touch-LCD-7 | Rev3.0 | [下载及烧录](ESP32-P4-WIFI6-Touch-LCD-7/README_ZH.md) |
| ESP32-P4-WIFI6-Touch-LCD-8 | Rev3.0 | [下载及烧录](ESP32-P4-WIFI6-Touch-LCD-8/README_ZH.md) |
| ESP32-P4-WIFI6-Touch-LCD-10.1 | Rev3.1 | [下载及烧录](ESP32-P4-WIFI6-Touch-LCD-10.1/README_ZH.md) |

擦除前请用 `esptool --chip esp32p4 --port PORT chip-id` 检查芯片版本。表中最低版本来自 20261105 镜像的引导程序和应用头。

## 固件声明

[`manifest.json`](manifest.json) 声明固件中心使用的型号 ID、固件文件及中英文说明，所有路径均相对于仓库根目录。新增固件版本时，须在声明中对应型号的列表里添加完整 BIN 路径，并同步更新该型号的 README。需要继续在固件中心展示的旧版本，应保留在声明列表中。
