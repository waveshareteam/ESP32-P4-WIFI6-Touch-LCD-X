# 06_I2SCodec

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 ES8311 播放内置 `canon.pcm`，也可选择回声模式。

## 硬件需求

ESP32-P4-WIFI6-Touch-LCD-X 开发板和扬声器。

## 怎么运行

在 ESP-IDF v6.1.1 环境中进入本目录执行以下命令。

```sh
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x
idf.py build flash monitor
```

## 预期现象

默认音乐模式下扬声器循环播放 PCM 录音。

## 常见问题

用 `idf.py menuconfig` 在 **Example Configuration** 选择音乐或回声模式。示例使用 I²S0，采样率为 16 kHz，MCLK 为采样率的 384 倍。
