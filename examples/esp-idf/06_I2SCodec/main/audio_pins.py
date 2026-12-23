"""Translate ESP Board Manager metadata for the standalone ES8311 driver."""
import sys
from pathlib import Path

import yaml

board = yaml.safe_load(Path(sys.argv[1]).read_text())
if board["board"] != "esp32_p4_wifi6_touch_lcd_x":
    raise ValueError("Select esp32_p4_wifi6_touch_lcd_x with idf.py bmgr")
io = {name: item.get("io") for name, item in board["peripherals"].items()}
bus = io["i2c_master"]
pins = io["i2s_audio_out"]
mapping = {
    "I2C_SCL_IO": bus["scl_io_num"], "I2C_SDA_IO": bus["sda_io_num"],
    "GPIO_OUTPUT_PA": io["gpio_pa_control"]["pin"],
    "I2S_MCK_IO": pins["mclk"], "I2S_BCK_IO": pins["bclk"], "I2S_WS_IO": pins["ws"],
    "I2S_DO_IO": pins["dout"], "I2S_DI_IO": io["i2s_audio_in"]["din"],
}
print(";".join(f"{key}=GPIO_NUM_{int(value)}" for key, value in mapping.items()))
