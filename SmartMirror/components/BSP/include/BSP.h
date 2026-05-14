#ifndef BSP_H
#define  BSP_H

/*INCLUDES*/
#include <stdint.h>
#include <stdbool.h>
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "SYSTEM_types.h"

/*DEFINES*/

/*TYPES*/
typedef struct pwm_channel_params_t
{
    ledc_mode_t     speed_mode;
    ledc_channel_t  channel;
    ledc_timer_t    timer;
} pwm_channel_params_t;

/*VARIABLES*/

/*FUNCTIONS*/
Status_t    BSP_GPIO_init           (gpio_num_t pin_number);
Status_t    BSP_GPIO_Set            (gpio_num_t pin_number);
Status_t    BSP_GPIO_Reset          (gpio_num_t pin_number);
int         BSP_Get_GPIO_State      (gpio_num_t pin_number);

Status_t    BSP_PWM_Init            (ledc_timer_config_t *pwm_timer_parameters, ledc_channel_config_t* pwm_parameters);
Status_t    BSP_PWM_Start_Duty      (pwm_channel_params_t *pwm_channel, uint32_t duty_cycle);
Status_t    BSP_PWM_Pause           (pwm_channel_params_t *pwm_channel);
Status_t    BSP_PWM_Resume          (pwm_channel_params_t *pwm_channel);
uint32_t    BSP_GetTick_ms          ();

#endif