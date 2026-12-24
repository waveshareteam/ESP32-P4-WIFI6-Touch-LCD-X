# ESP-Brookesia

[English](README.md) | [简体中文](README_ZH.md)

## 功能

运行出厂桌面，提供绘画、计算器、相机、音乐、AVI 播放、设置和小智语音控制等功能。详见[应用与分区说明](GUIDE_ZH.md)。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 及其对应屏幕。视频播放器读取 `/sdcard/avi` 里的 MJPEG AVI 文件，音乐播放器读取内置 SPIFFS 曲目。

## 怎么运行

在新的工程副本中进入本目录，使用 ESP-IDF v6.1.1。只执行一条[对应屏幕的选板命令](../esp-idf/README_ZH.md#屏幕选择)，并配套使用下表中的样式配置。

| LCD | Board Manager | SDKCONFIG_DEFAULTS | UI |
| --- | --- | --- | --- |
| 7″ | `-a lcd_7_dsi_touch_a` | `sdkconfig.defaults.lcd-7` | 1280 × 720 |
| 8″ | `-a lcd_8_dsi_touch_a` | `sdkconfig.defaults.lcd-8` | 1280 × 800 |
| 10.1″ | `esp32_p4_wifi6_touch_lcd_x` | `sdkconfig.defaults.lcd-10-1` | 1280 × 800 |

```sh
python -m pip install --upgrade esp-bmgr-assist
# 7″
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x -a lcd_7_dsi_touch_a
idf.py -DSDKCONFIG_DEFAULTS="sdkconfig.defaults;components/gen_bmgr_codes/board_manager.defaults;sdkconfig.defaults.lcd-7" build flash monitor
```

## 预期现象

画面旋转 270°，显示横屏桌面。在设置中通过 [ESP32-C6](../../docs/p4-c6-hosted-wifi_ZH.md) 联网后再启动小智。

## 常见问题

更换语音模型、分区或 SPIFFS 资源后需要完整烧录。Rev1.x 请参阅[芯片配置](../../docs/silicon-revisions_ZH.md)，恢复出厂时请核对[固件型号](../../firmware/)。
