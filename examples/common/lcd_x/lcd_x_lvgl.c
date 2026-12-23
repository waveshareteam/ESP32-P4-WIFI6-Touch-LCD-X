#include "lcd_x_lvgl.h"

lv_display_t *lcd_x_lvgl_start(esp_lcd_panel_handle_t *panel)
{
    esp_lv_adapter_config_t adapter = ESP_LV_ADAPTER_DEFAULT_CONFIG();
    ESP_ERROR_CHECK(esp_lv_adapter_init(&adapter));
    esp_lcd_panel_handle_t lcd;
    esp_lcd_panel_io_handle_t io;
    ESP_ERROR_CHECK(lcd_x_panel_start(3, &lcd, &io));
    esp_lv_adapter_display_config_t config = {
        .panel = lcd,
        .panel_io = io,
        .profile = {
            .interface = ESP_LV_ADAPTER_PANEL_IF_MIPI_DSI,
            .rotation = ESP_LV_ADAPTER_ROTATE_0,
            .hor_res = lcd_x_width(),
            .ver_res = lcd_x_height(),
            .buffer_height = 50,
        },
        .tear_avoid_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_TRIPLE_PARTIAL,
    };
    lv_display_t *display = esp_lv_adapter_register_display(&config);
    ESP_ERROR_CHECK(display ? ESP_OK : ESP_FAIL);
    esp_lcd_touch_handle_t touch;
    ESP_ERROR_CHECK(lcd_x_touch_start(&touch));
    const esp_lv_adapter_touch_config_t input = ESP_LV_ADAPTER_TOUCH_DEFAULT_CONFIG(display, touch);
    ESP_ERROR_CHECK(esp_lv_adapter_register_touch(&input) ? ESP_OK : ESP_FAIL);
    ESP_ERROR_CHECK(esp_lv_adapter_start());
    if (panel) {
        *panel = lcd;
    }
    return display;
}
