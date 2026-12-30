idf_component_register(SRCS "main.c"
                    INCLUDE_DIRS "."
                    REQUIRES esp_driver_i2c Fusion esp_adc esp_timer esp_wifi nvs_flash
                    )
