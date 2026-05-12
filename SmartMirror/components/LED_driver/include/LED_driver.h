#ifndef LED_DRIVER_H
#define  LED_DRIVER_H

#include <stdint.h>
#include <stdbool.h>
#include "driver/gpio.h"
#include "SYSTEM_types.h"
#include "BSP.h"

Status_t    LED_Driver_Init_LED         (gpio_num_t pin_number);
Status_t    LED_Driver_Set_LED          (void);
Status_t    LED_Driver_Reset_LED        (void);
Status_t    LED_Driver_Toggle_LED       (void);
int         LED_Driver_Get_State_LED    (void);

#endif