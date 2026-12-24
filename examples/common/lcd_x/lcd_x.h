#pragma once

#include "esp_lcd_mipi_dsi.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_touch.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t lcd_x_panel_start(unsigned buffers, esp_lcd_panel_handle_t *panel, esp_lcd_panel_io_handle_t *io);
esp_err_t lcd_x_backlight_on(void);
esp_err_t lcd_x_touch_start(esp_lcd_touch_handle_t *touch);
unsigned lcd_x_width(void);
unsigned lcd_x_height(void);

#ifdef __cplusplus
}
#endif
