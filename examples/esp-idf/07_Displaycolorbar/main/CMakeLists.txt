set(lcd_x "${CMAKE_CURRENT_LIST_DIR}/../../../common/lcd_x")
idf_component_register(
    PRIV_INCLUDE_DIRS "${lcd_x}"
    SRCS "${lcd_x}/lcd_x.c" "test_esp_lcd.c")
