# 01_HowToCreateProject

[English](README.md) | [简体中文](README_ZH.md)

## 功能

以空的 `app_main()` 创建工程。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板。

## 怎么运行

在 ESP-IDF v6.1.1 环境中进入本目录执行以下命令。

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## 预期现象

启动日志结束后主任务返回。

## 常见问题

程序没有应用层输出。
