# 08_lvgl_demo_v9

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在触摸屏上运行 LVGL 9 性能测试。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板。

## 怎么运行

在 ESP-IDF v6.1.1 环境中进入本目录，7 或 8 英寸请使用[对应选屏参数](../README_ZH.md#屏幕选择)。以下命令默认选择 10.1 英寸。

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## 预期现象

屏幕轮流显示不同的测试场景。

## 常见问题

默认调用 `lv_demo_benchmark()`。测试控件时可将该调用替换为 `lv_demo_widgets()`。
