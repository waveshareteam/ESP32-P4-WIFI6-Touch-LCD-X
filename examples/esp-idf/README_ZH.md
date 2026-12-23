# ESP-IDF

[English](README.md) | [简体中文](README_ZH.md)

使用 ESP-IDF v6.1.1，目标为 esp32p4。请在示例目录使用独立的构建目录和 sdkconfig。所有示例固定使用 `waveshare/waveshare_boards` 0.3.9，显示和音频适配代码位于与 `esp-idf` 同级的 [common](../common/)。

## 屏幕选择

在当前 IDF 环境安装 `esp-bmgr-assist`。从下表选择**一条**命令执行，再运行 `idf.py build flash monitor`。示例 01–06 与屏幕尺寸无关，使用基础板卡即可。

| 屏幕 | 选板命令 |
| --- | --- |
| 7″ ILI9881C | `idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x -a lcd_7_dsi_touch_a` |
| 8″ JD9365 | `idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x -a lcd_8_dsi_touch_a` |
| 10.1″ JD9365 | `idf.py bmgr -b esp32_p4_wifi6_touch_lcd_x` |

切换屏幕会替换生成的板卡文件。更换屏幕或[芯片版本](../../docs/silicon-revisions_ZH.md)时请使用新的工程副本。出厂工程还需选择[横屏样式表](../factory/README_ZH.md)。

## 媒体文件

示例 10 支持将 MJPEG 和 AAC 封装到 MP4 文件。7 英寸屏使用 720 × 1280，另外两款使用 800 × 1280。

```sh
ffmpeg -i input.mp4 -c:v mjpeg -q:v 6 -vf scale=720:1280 -r 20 -c:a aac test_video.mp4
```

[示例列表](../../README_ZH.md#-示例) · [组件说明](../../docs/components_ZH.md)
