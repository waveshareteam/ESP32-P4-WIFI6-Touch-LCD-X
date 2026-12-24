#pragma once
#include "esp_codec_dev.h"
#include "esp_err.h"

esp_err_t lcd_x_audio_start(esp_codec_dev_handle_t *speaker, esp_codec_dev_handle_t *microphone);
