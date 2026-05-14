idf_component_register(SRCS "BSP.c"
                    REQUIRES esp_driver_gpio
                    REQUIRES esp_driver_ledc
                    REQUIRES System_files
                    INCLUDE_DIRS "include")
