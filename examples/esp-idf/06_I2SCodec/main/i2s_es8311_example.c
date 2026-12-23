/*
 * SPDX-FileCopyrightText: 2021-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2s_std.h"
#include "driver/gpio.h"
#include "esp_system.h"
#include "esp_check.h"
#include "esp_board_manager_includes.h"
#include "example_config.h"

static const char *TAG = "i2s_es8311";
static const char err_reason[][30] = {"input param is invalid",
                                      "operation timeout"
                                     };
static i2s_chan_handle_t tx_handle = NULL;
static i2s_chan_handle_t rx_handle = NULL;

/* Import music file as buffer */
#if CONFIG_EXAMPLE_MODE_MUSIC
extern const uint8_t music_pcm_start[] asm("_binary_canon_pcm_start");
extern const uint8_t music_pcm_end[]   asm("_binary_canon_pcm_end");
#endif

// This example uses both directions of the ES8311, not the factory ES7210 input.
// Keep I2C0, I2S0 and 384 x fs while taking the wiring from the selected board.
static esp_err_t audio_init(void)
{
    const i2c_master_bus_config_t *master;
    const periph_i2s_config_t *audio;
    const dev_audio_codec_config_t *dac;
    ESP_ERROR_CHECK(esp_board_manager_get_periph_config(ESP_BOARD_PERIPH_NAME_I2C_MASTER, (void **)&master));
    ESP_ERROR_CHECK(esp_board_manager_get_periph_config(ESP_BOARD_PERIPH_NAME_I2S_AUDIO_OUT, (void **)&audio));
    ESP_ERROR_CHECK(esp_board_manager_get_device_config(ESP_BOARD_DEVICE_NAME_AUDIO_DAC, (void **)&dac));
    i2c_master_bus_config_t bus = *master;
    bus.i2c_port = I2C_NUM_0;
    bus.intr_priority = 0;
    bus.glitch_ignore_cnt = 0;
    bus.flags.enable_internal_pullup = true;
    ESP_ERROR_CHECK(esp_board_periph_override_config(dac->i2c_cfg.name, &bus, sizeof(bus)));
    audio_codec_i2c_cfg_t ctrl = {.addr = dac->i2c_cfg.address, .clock_speed_hz = 100000};
    ESP_ERROR_CHECK(esp_board_periph_ref_handle(dac->i2c_cfg.name, &ctrl.bus_handle));

    const i2s_tdm_gpio_config_t pins = audio->i2s_cfg.tdm.gpio_cfg;
    i2s_chan_config_t channels = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    channels.auto_clear = true;
    ESP_ERROR_CHECK(i2s_new_channel(&channels, &tx_handle, &rx_handle));
    i2s_std_config_t std = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(EXAMPLE_SAMPLE_RATE),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {.mclk = pins.mclk, .bclk = pins.bclk, .ws = pins.ws, .dout = pins.dout, .din = pins.din},
    };
    std.clk_cfg.mclk_multiple = EXAMPLE_MCLK_MULTIPLE;
    ESP_ERROR_CHECK(i2s_channel_init_std_mode(tx_handle, &std));
    ESP_ERROR_CHECK(i2s_channel_init_std_mode(rx_handle, &std));
    ESP_ERROR_CHECK(i2s_channel_enable(tx_handle));
    ESP_ERROR_CHECK(i2s_channel_enable(rx_handle));

    // The standalone ES8311 component uses the legacy I2C driver, which conflicts
    // with Board Manager. Use the ES8311 driver provided by esp_codec_dev.
    es8311_codec_cfg_t es = {
        .ctrl_if = audio_codec_new_i2c_ctrl(&ctrl),
        .gpio_if = audio_codec_new_gpio(),
        .sys_cfg = dac->codec_sys_cfg,
        .pa_cfg = dac->codec_pa_cfg,
    };
    ESP_RETURN_ON_FALSE(es.ctrl_if && es.gpio_if, ESP_FAIL, TAG, "Codec control");
    audio_codec_i2s_cfg_t i2s = {.port = I2S_NUM_0, .tx_handle = tx_handle, .rx_handle = rx_handle};
    esp_codec_dev_cfg_t dev = {
        .dev_type = ESP_CODEC_DEV_TYPE_IN_OUT,
        .codec_if = es8311_codec_new(&es),
        .data_if = audio_codec_new_i2s_data(&i2s),
    };
    ESP_RETURN_ON_FALSE(dev.codec_if && dev.data_if, ESP_FAIL, TAG, "ES8311 interfaces");
    esp_codec_dev_handle_t codec = esp_codec_dev_new(&dev);
    ESP_RETURN_ON_FALSE(codec, ESP_FAIL, TAG, "ES8311 device");
    esp_codec_dev_sample_info_t fs = {
        .sample_rate = EXAMPLE_SAMPLE_RATE, .mclk_multiple = EXAMPLE_MCLK_MULTIPLE,
        .channel = 2, .bits_per_sample = 16,
    };
    ESP_ERROR_CHECK(esp_codec_dev_open(codec, &fs));
    ESP_ERROR_CHECK(esp_codec_dev_set_out_vol(codec, EXAMPLE_VOICE_VOLUME));
#if CONFIG_EXAMPLE_MODE_ECHO
    ESP_ERROR_CHECK(esp_codec_dev_set_in_gain(codec, 6.0f * EXAMPLE_MIC_GAIN));
#endif
    return ESP_OK;
}

#if CONFIG_EXAMPLE_MODE_MUSIC
static void i2s_music(void *args)
{
    esp_err_t ret = ESP_OK;
    size_t bytes_write = 0;
    uint8_t *data_ptr = (uint8_t *)music_pcm_start;

    /* (Optional) Disable TX channel and preload the data before enabling the TX channel,
     * so that the valid data can be transmitted immediately */
    ESP_ERROR_CHECK(i2s_channel_disable(tx_handle));
    ESP_ERROR_CHECK(i2s_channel_preload_data(tx_handle, data_ptr, music_pcm_end - data_ptr, &bytes_write));
    data_ptr += bytes_write;  // Move forward the data pointer

    /* Enable the TX channel */
    ESP_ERROR_CHECK(i2s_channel_enable(tx_handle));
    while (1) {
        /* Write music to earphone */
        ret = i2s_channel_write(tx_handle, data_ptr, music_pcm_end - data_ptr, &bytes_write, portMAX_DELAY);
        if (ret != ESP_OK) {
            /* Since we set timeout to 'portMAX_DELAY' in 'i2s_channel_write'
               so you won't reach here unless you set other timeout value,
               if timeout detected, it means write operation failed. */
            ESP_LOGE(TAG, "[music] i2s write failed, %s", err_reason[ret == ESP_ERR_TIMEOUT]);
            abort();
        }
        if (bytes_write > 0) {
            ESP_LOGI(TAG, "[music] i2s music played, %d bytes are written.", bytes_write);
        } else {
            ESP_LOGE(TAG, "[music] i2s music play failed.");
            abort();
        }
        data_ptr = (uint8_t *)music_pcm_start;
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
    vTaskDelete(NULL);
}

#else
static void i2s_echo(void *args)
{
    int *mic_data = malloc(EXAMPLE_RECV_BUF_SIZE);
    if (!mic_data) {
        ESP_LOGE(TAG, "[echo] No memory for read data buffer");
        abort();
    }
    esp_err_t ret = ESP_OK;
    size_t bytes_read = 0;
    size_t bytes_write = 0;
    ESP_LOGI(TAG, "[echo] Echo start");

    while (1) {
        memset(mic_data, 0, EXAMPLE_RECV_BUF_SIZE);
        /* Read sample data from mic */
        ret = i2s_channel_read(rx_handle, mic_data, EXAMPLE_RECV_BUF_SIZE, &bytes_read, 1000);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "[echo] i2s read failed, %s", err_reason[ret == ESP_ERR_TIMEOUT]);
            abort();
        }
        /* Write sample data to earphone */
        ret = i2s_channel_write(tx_handle, mic_data, EXAMPLE_RECV_BUF_SIZE, &bytes_write, 1000);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "[echo] i2s write failed, %s", err_reason[ret == ESP_ERR_TIMEOUT]);
            abort();
        }
        if (bytes_read != bytes_write) {
            ESP_LOGW(TAG, "[echo] %d bytes read but only %d bytes are written", bytes_read, bytes_write);
        }
    }
    vTaskDelete(NULL);
}
#endif

void app_main(void)
{
    ESP_ERROR_CHECK(audio_init());
    ESP_LOGI(TAG, "ES8311 codec initialized");
#if CONFIG_EXAMPLE_MODE_MUSIC
    /* Play a piece of music in music mode */
    xTaskCreate(i2s_music, "i2s_music", 4096, NULL, 5, NULL);
#else
    /* Echo the sound from MIC in echo mode */
    xTaskCreate(i2s_echo, "i2s_echo", 8192, NULL, 5, NULL);
#endif
}
