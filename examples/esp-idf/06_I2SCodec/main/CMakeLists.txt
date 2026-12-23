idf_component_register(SRCS "i2s_es8311_example.c"
                       PRIV_REQUIRES gen_bmgr_codes esp_driver_i2s esp_driver_gpio
                       EMBED_FILES "canon.pcm")

# The ES8311 driver uses legacy I2C. Read the selected board at build time to
# keep the new I2C runtime out of the image and leave room for the PCM sample.
idf_component_set_property(espressif__esp_board_manager WHOLE_ARCHIVE FALSE)
idf_component_set_property(gen_bmgr_codes WHOLE_ARCHIVE FALSE)
set(metadata "${PROJECT_DIR}/components/gen_bmgr_codes/gen_board_metadata.yaml")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${metadata}")
execute_process(COMMAND "${PYTHON}" "${CMAKE_CURRENT_LIST_DIR}/audio_pins.py" "${metadata}"
                OUTPUT_VARIABLE audio_pins OUTPUT_STRIP_TRAILING_WHITESPACE
                COMMAND_ERROR_IS_FATAL ANY)
target_compile_definitions(${COMPONENT_LIB} PRIVATE ${audio_pins})
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-error=overflow)

# es8311 includes driver/gpio.h, which IDF 6 no longer re-exports from driver.
idf_component_get_property(es8311_lib espressif__es8311 COMPONENT_LIB)
target_link_libraries(${es8311_lib} PUBLIC idf::esp_driver_gpio)
