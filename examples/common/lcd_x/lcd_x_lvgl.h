#pragma once
#include "lcd_x.h"
#include "esp_lv_adapter.h"

#ifdef __cplusplus
extern "C" {
#endif
lv_display_t *lcd_x_lvgl_start(esp_lcd_panel_handle_t *panel);
#ifdef __cplusplus
}
#endif
