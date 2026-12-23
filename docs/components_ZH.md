# 组件说明

[English](./components.md)

12 个 IDF 示例和[出厂工程](../examples/factory/README_ZH.md)使用 `waveshare/waveshare_boards` 0.3.9 提供的 `esp32_p4_wifi6_touch_lcd_x`。按[选屏说明](../examples/esp-idf/README_ZH.md#屏幕选择)运行 `idf.py bmgr`。板卡组件引入 ESP Board Manager，生成文件只保留在本地。

[显示和音频适配代码](../examples/common/lcd_x/)保留竖屏示例和横屏出厂工程各自的配置。ES8311 示例在编译时读取 Board Manager 生成的引脚信息，以保留独立 I²C 驱动和 PCM 音频。Arduino 使用[原生引脚映射](../examples/arduino/libraries/board_config/lcd_x_pins.h)。

显示示例 07–12 及出厂工程直接或通过本地 Brookesia 核心选择 LVGL 9.5.0。Arduino 使用随附的 LVGL 9.3.0。
