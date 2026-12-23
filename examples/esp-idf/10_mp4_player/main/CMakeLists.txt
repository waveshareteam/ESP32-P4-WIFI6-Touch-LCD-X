set(lcd_x "${CMAKE_CURRENT_LIST_DIR}/../../../common/lcd_x")
idf_component_register(
    PRIV_INCLUDE_DIRS "${lcd_x}"
    SRCS "${lcd_x}/lcd_x.c" "${lcd_x}/lcd_x_audio.c" "main.c" "app_stream_adapter.c" "app_extractor.c"
    INCLUDE_DIRS ".")
