idf_component_register(SRCS "station_example_main.c" INCLUDE_DIRS "." PRIV_REQUIRES gen_bmgr_codes esp_wifi esp_event esp_netif nvs_flash)
# Select the board without linking unrelated camera, LCD and audio device tables.
# Hosted Wi-Fi uses the application's own SDIO configuration.
idf_component_set_property(espressif__esp_board_manager WHOLE_ARCHIVE FALSE)
idf_component_set_property(gen_bmgr_codes WHOLE_ARCHIVE FALSE)
