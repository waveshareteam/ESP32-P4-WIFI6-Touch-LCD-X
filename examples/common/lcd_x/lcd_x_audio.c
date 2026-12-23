#include "lcd_x_audio.h"
#include "esp_board_manager_includes.h"
#include "esp_check.h"

// ES7210 SDP Interface 2. The two-microphone USB stream uses standard I2S.
#define ES7210_SDP_INTERFACE2 0x12
#define ES7210_STEREO_I2S    0x00

static const char *TAG = "lcd_x_audio";

static esp_err_t start_codec(const char *name, esp_codec_dev_handle_t *handle)
{
    const dev_audio_codec_config_t *base;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config(name, (void **)&base), TAG, "Codec config");
    dev_audio_codec_config_t cfg = *base;
    cfg.i2c_cfg.frequency = 100000;
    if (cfg.dac_enabled) {
        cfg.codec_pa_cfg.hw_gain.pa_voltage = 5.0f;
        cfg.codec_pa_cfg.hw_gain.codec_dac_voltage = 3.3f;
    } else {
        // Exclude the factory application's third (echo reference) channel.
        cfg.codec_adc_cfg.label = "FL,FR";
    }
    ESP_RETURN_ON_ERROR(esp_board_device_override_config(name, &cfg, sizeof(cfg)), TAG, "Codec settings");
    ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name(name), TAG, "Codec init");
    dev_audio_codec_handles_t *codec;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_handle(name, (void **)&codec), TAG, "Codec handle");
    *handle = codec->codec_dev;
    return ESP_OK;
}

esp_err_t lcd_x_audio_start(esp_codec_dev_handle_t *speaker, esp_codec_dev_handle_t *microphone)
{
    // MP4 and USB start in Philips mono mode. Only the factory application uses TDM.
    const char *ports[] = {ESP_BOARD_PERIPH_NAME_I2S_AUDIO_OUT, ESP_BOARD_PERIPH_NAME_I2S_AUDIO_IN};
    for (int i = 0; i < 2; ++i) {
        const periph_i2s_config_t *base;
        ESP_RETURN_ON_ERROR(esp_board_manager_get_periph_config(ports[i], (void **)&base), TAG, "I2S config");
        periph_i2s_config_t cfg = *base;
        cfg.mode = I2S_COMM_MODE_STD;
        const i2s_tdm_gpio_config_t pins = base->i2s_cfg.tdm.gpio_cfg;
        cfg.i2s_cfg.std = (i2s_std_config_t){
            .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(22050),
            .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO),
            .gpio_cfg = {.mclk = pins.mclk, .bclk = pins.bclk, .ws = pins.ws, .dout = pins.dout, .din = pins.din},
        };
        ESP_RETURN_ON_ERROR(esp_board_periph_override_config(ports[i], &cfg, sizeof(cfg)), TAG, "I2S mode");
    }
    ESP_RETURN_ON_ERROR(start_codec(ESP_BOARD_DEVICE_NAME_AUDIO_DAC, speaker), TAG, "ES8311");
    if (microphone) {
        ESP_RETURN_ON_ERROR(start_codec(ESP_BOARD_DEVICE_NAME_AUDIO_ADC, microphone), TAG, "ES7210");
        // esp_codec_dev 2 initializes this register to 0x02 even for two inputs.
        return esp_codec_dev_write_reg(*microphone, ES7210_SDP_INTERFACE2, ES7210_STEREO_I2S);
    }
    // The player initializes the duplex bus even when only the speaker is opened.
    void *rx;
    return esp_board_periph_ref_handle(ESP_BOARD_PERIPH_NAME_I2S_AUDIO_IN, &rx);
}
