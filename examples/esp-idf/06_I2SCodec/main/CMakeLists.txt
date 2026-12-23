idf_component_register(SRCS "i2s_es8311_example.c"
                       PRIV_REQUIRES esp_driver_i2s esp_driver_gpio esp_board_manager
                       EMBED_FILES "canon.pcm")
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-error=overflow)
