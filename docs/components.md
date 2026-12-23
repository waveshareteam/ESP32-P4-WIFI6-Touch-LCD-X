# Component notes

[中文版本](./components_ZH.md)

All 12 IDF projects and [factory firmware](../examples/factory/) select `esp32_p4_wifi6_touch_lcd_x` from `waveshare/waveshare_boards` 0.3.9. Run `idf.py bmgr` as described in the [panel guide](../examples/esp-idf/README.md#panel-selection). The board pack brings in ESP Board Manager. Generated files stay local.

[Display and audio adapters](../examples/common/lcd_x/) keep the portrait examples separate from the factory landscape UI. The ES8311 example reads pins from Board Manager metadata at build time to keep its standalone I²C driver and PCM sample. Arduino uses its own [pin mapping](../examples/arduino/libraries/board_config/lcd_x_pins.h).

Display examples 07–12 and the factory project select LVGL 9.5.0, directly or through the local Brookesia core. Arduino uses its bundled LVGL 9.3.0.
