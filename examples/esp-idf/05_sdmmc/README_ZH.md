# 05_sdmmc

[English](README.md) | [简体中文](README_ZH.md)

## 功能

挂载 microSD 卡，写入、重命名并回读文件。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板和一张备用 FAT32 microSD 卡。

## 怎么运行

在 ESP-IDF v6.1.1 环境中进入本目录执行以下命令。

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## 预期现象

串口依次显示卡信息、文件内容和卸载提示。

## 常见问题

请使用备用卡。程序会覆盖 `foo.txt` 和 `nihao.txt`，开启格式化选项可能清除卡内数据。
