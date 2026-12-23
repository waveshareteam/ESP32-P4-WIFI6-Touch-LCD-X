set(lcd_x "${CMAKE_CURRENT_LIST_DIR}/../../../common/lcd_x")
set(srcs "main.c" "app_video.c")

idf_component_register(
    PRIV_INCLUDE_DIRS "${lcd_x}" .
    SRCS "${lcd_x}/lcd_x.c" "${lcd_x}/lcd_x_lvgl.c" "${srcs}"
)
idf_build_get_property(build_components BUILD_COMPONENTS)
if("lvgl__lvgl" IN_LIST build_components)
    idf_component_get_property(LVGL_LIB lvgl__lvgl COMPONENT_LIB)
    if(TARGET ${LVGL_LIB})
        target_compile_options(${LVGL_LIB} PRIVATE -Wno-error=attributes -Wno-error=cpp)
    endif()
endif()
