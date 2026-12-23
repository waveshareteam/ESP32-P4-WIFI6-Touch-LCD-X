#include "lcd_x.h"
#include "esp_board_manager_includes.h"
#include "esp_check.h"

static const char *TAG = "lcd_x";
static periph_ledc_handle_t *backlight;
static unsigned width, height;

unsigned lcd_x_width(void) { return width; }
unsigned lcd_x_height(void) { return height; }

esp_err_t lcd_x_panel_start(unsigned buffers, esp_lcd_panel_handle_t *panel, esp_lcd_panel_io_handle_t *io)
{
    const char *name = ESP_BOARD_DEVICE_NAME_DISPLAY_LCD;
    const dev_display_lcd_config_t *base;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config(name, (void **)&base), TAG, "LCD config");
    dev_display_lcd_config_t cfg = *base;
    // Unlike the factory UI, the IDF examples use direct DPI buffers without DMA2D.
    cfg.sub_cfg.dsi.use_dma2d = false;
    cfg.sub_cfg.dsi.dpi_config.num_fbs = buffers;
    ESP_RETURN_ON_ERROR(esp_board_device_override_config(name, &cfg, sizeof(cfg)), TAG, "DPI buffers");
    width = cfg.lcd_width;
    height = cfg.lcd_height;

    // Keep the example bus settings. The factory profile enables pull-ups and filtering.
    const i2c_master_bus_config_t *bus;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_periph_config(ESP_BOARD_PERIPH_NAME_I2C_MASTER, (void **)&bus), TAG, "I2C config");
    i2c_master_bus_config_t i2c = *bus;
    i2c.flags.enable_internal_pullup = false;
    i2c.glitch_ignore_cnt = 0;
    i2c.intr_priority = 0;
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config(ESP_BOARD_PERIPH_NAME_I2C_MASTER, &i2c, sizeof(i2c)), TAG, "I2C");
    ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_LCD_BRIGHTNESS), TAG, "Backlight");
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_handle(ESP_BOARD_DEVICE_NAME_LCD_BRIGHTNESS, (void **)&backlight), TAG, "LEDC");
    ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name(name), TAG, "Panel");
    dev_display_lcd_handles_t *lcd;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_handle(name, (void **)&lcd), TAG, "Panel handles");
    *panel = lcd->panel_handle;
    if (io) {
        *io = lcd->io_handle;
    }
    return ESP_OK;
}

esp_err_t lcd_x_backlight_on(void)
{
    ESP_RETURN_ON_FALSE(backlight, ESP_ERR_INVALID_STATE, TAG, "Panel not ready");
    return ledc_set_duty_and_update(backlight->speed_mode, backlight->channel, 1023, 0);
}

esp_err_t lcd_x_touch_start(esp_lcd_touch_handle_t *touch)
{
    dev_lcd_touch_handles_t *handles;
    ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_LCD_TOUCH), TAG, "GT911");
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_handle(ESP_BOARD_DEVICE_NAME_LCD_TOUCH, (void **)&handles), TAG, "Touch handle");
    *touch = handles->touch_handle;
    return ESP_OK;
}
