#ifndef LED_DRIVER_H
#define  LED_DRIVER_H

/*INCLUDES*/
#include <stdint.h>
#include <stdbool.h>
#include "driver/gpio.h"
#include "SYSTEM_types.h"
#include "BSP.h"

/*DEFINES*/
#define LED_STRIP_GPIO_PIN_NUMBER 32

/*VARIABLES*/

 /*FUNCTIONS*/
Status_t            LED_Driver_Init_LED              (pwm_channel_params_t *pwm_parameters);
Status_t            LED_Driver_Deinit_LED            (void);

LED_Strip_Modes_t   LED_Driver_Get_Current_Mode      (void);

Status_t            LED_Driver_Switch_To_GPIO_Mode   (void);
Status_t            LED_Driver_GPIO_Set_LED          (void);
Status_t            LED_Driver_GPIO_Reset_LED        (void);
Status_t            LED_Driver_GPIO_Toggle_LED       (void);
int                 LED_Driver_GPIO_Get_State_LED    (void);

Status_t            LED_Driver_Switch_To_PWM_Mode    (void);
Status_t            LED_Driver_PWM_Set_Duty_Cycle    (float percent);


#endif