#ifndef BSP_H
#define  BSP_H

#include <stdint.h>
#include <stdbool.h>
#include "driver/gpio.h"
#include "SYSTEM_types.h"


Status_t    BSP_GPIO_init       (gpio_num_t pin_number);
Status_t    BSP_GPIO_Set        (gpio_num_t pin_number);
Status_t    BSP_GPIO_Reset      (gpio_num_t pin_number);
int         BSP_Get_GPIO_State  (gpio_num_t pin_number);


#endif