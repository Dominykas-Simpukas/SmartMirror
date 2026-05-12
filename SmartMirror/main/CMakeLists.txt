idf_component_register(SRCS "main.c"
                  REQUIRES esp_driver_gpio
                  REQUIRES I2S_driver
                  REQUIRES LED_driver
                  INCLUDE_DIRS ".")