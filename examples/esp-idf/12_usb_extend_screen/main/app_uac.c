/*
 * SPDX-FileCopyrightText: 2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "app_usb.h"
#include "esp_log.h"
#include "usb_device_uac.h"
#include "lcd_x_audio.h"
#include "usb_descriptors.h"

static esp_codec_dev_handle_t speaker, microphone;


static const char *TAG = "app_uac";

static esp_err_t uac_device_output_cb(uint8_t *buf, size_t len, void *arg)
{
    return esp_codec_dev_write(speaker, buf, len);
}

static esp_err_t uac_device_input_cb(uint8_t *buf, size_t len, size_t *bytes_read, void *arg)
{
    esp_err_t ret = esp_codec_dev_read(microphone, buf, len);
    *bytes_read = ret == ESP_OK ? len : 0;
    return ret;
}

static void uac_device_set_mute_cb(uint32_t mute, void *arg)
{
    ESP_LOGD(TAG, "uac_device_set_mute_cb: %"PRIu32"", mute);
    esp_codec_dev_set_out_mute(speaker, mute);
}

static void uac_device_set_volume_cb(uint32_t volume, void *arg)
{
    ESP_LOGD(TAG, "uac_device_set_volume_cb: %"PRIu32"", volume);
    esp_codec_dev_set_out_vol(speaker, volume);
}

esp_err_t app_uac_init(void)
{
    ESP_ERROR_CHECK(lcd_x_audio_start(&speaker, &microphone));
    esp_codec_dev_sample_info_t fs = {
        .sample_rate = CONFIG_UAC_SAMPLE_RATE,
        .bits_per_sample = 16,
        .channel = CONFIG_UAC_SPEAKER_CHANNEL_NUM,
    };
    ESP_ERROR_CHECK(esp_codec_dev_set_in_gain(microphone, 24.0f));
    ESP_ERROR_CHECK(esp_codec_dev_open(speaker, &fs));
    ESP_ERROR_CHECK(esp_codec_dev_open(microphone, &fs));

    uac_device_config_t config = {
        .skip_tinyusb_init = true,
        .output_cb = uac_device_output_cb,
        .input_cb = uac_device_input_cb,
        .set_mute_cb = uac_device_set_mute_cb,
        .set_volume_cb = uac_device_set_volume_cb,
        .cb_ctx = NULL,
        .spk_itf_num = ITF_NUM_AUDIO_STREAMING_SPK,
        .mic_itf_num = ITF_NUM_AUDIO_STREAMING_MIC,
    };

    uac_device_init(&config);

    return ESP_OK;
}
