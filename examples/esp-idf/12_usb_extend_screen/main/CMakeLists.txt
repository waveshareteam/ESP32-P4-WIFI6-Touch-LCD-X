set(lcd_x "${CMAKE_CURRENT_LIST_DIR}/../../../common/lcd_x")
set(srcs "app_hid.c" "app_uac.c" "app_usb.c" "app_vendor.c"
         "usb_extend_screen.c" "usb_frame.c" "app_lcd_p4.c")

if(CONFIG_HID_TOUCH_ENABLE)
    list (APPEND srcs "app_touch.c")
endif()

if(CONFIG_UAC_AUDIO_ENABLE)
    list (APPEND srcs "app_uac.c")
endif()

idf_component_register(
    PRIV_INCLUDE_DIRS "${lcd_x}"
    SRCS "${lcd_x}/lcd_x.c" "${lcd_x}/lcd_x_audio.c" ${srcs}
                       INCLUDE_DIRS "include" "tusb")

# Determine whether tinyusb is fetched from component registry or from local path
idf_build_get_property(build_components BUILD_COMPONENTS)
if(tinyusb IN_LIST build_components)
    set(tinyusb_name tinyusb) # Local component
else()
    set(tinyusb_name espressif__tinyusb) # Managed component
endif()

idf_component_get_property(tusb_lib ${tinyusb_name} COMPONENT_LIB)
target_include_directories(${tusb_lib} PUBLIC "${PROJECT_DIR}/main/tusb")
target_sources(${tusb_lib} PRIVATE "${PROJECT_DIR}/main/tusb/usb_descriptors.c")

cmake_policy(SET CMP0079 NEW)
target_link_libraries(${tusb_lib} PRIVATE ${COMPONENT_LIB})

idf_build_get_property(build_components BUILD_COMPONENTS)
if("lvgl__lvgl" IN_LIST build_components)
    idf_component_get_property(LVGL_LIB lvgl__lvgl COMPONENT_LIB)
    if(TARGET ${LVGL_LIB})
        target_compile_options(${LVGL_LIB} PRIVATE -Wno-error=attributes -Wno-error=cpp)
    endif()
endif()

if("espressif__esp_lcd_ili9881c" IN_LIST build_components)
    target_compile_definitions(${tusb_lib} PRIVATE LCD_X_ILI9881C=1)
endif()
