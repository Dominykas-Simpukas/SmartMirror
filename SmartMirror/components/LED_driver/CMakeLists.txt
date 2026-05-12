idf_component_register(SRCS "LED_driver.c"
                    REQUIRES esp_driver_gpio
                    REQUIRES System_files
                    REQUIRES BSP
                    INCLUDE_DIRS "include")
