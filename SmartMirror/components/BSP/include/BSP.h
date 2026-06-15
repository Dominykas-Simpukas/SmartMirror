#ifndef BSP_H
#define  BSP_H

/*INCLUDES*/
#include <stdint.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "SYSTEM_types.h"

/*DEFINES*/

/*TYPES*/
typedef struct pwm_channel_params_t
{
    ledc_timer_config_t     clock_config;
    ledc_channel_config_t   gpio_config;
} pwm_channel_params_t;

/*VARIABLES*/

/*FUNCTIONS*/
Status_t    BSP_GPIO_init           (gpio_num_t pin_number);
Status_t    BSP_GPIO_deinit         (gpio_num_t pin_number);
Status_t    BSP_GPIO_Set            (gpio_num_t pin_number);
Status_t    BSP_GPIO_Reset          (gpio_num_t pin_number);
int         BSP_Get_GPIO_State      (gpio_num_t pin_number);

Status_t    BSP_PWM_Init            (pwm_channel_params_t *pwm_channel);
Status_t    BSP_PWM_deinit          (pwm_channel_params_t *pwm_channel);
Status_t    BSP_PWM_Pin_Set         (uint32_t gpio_pin_number, pwm_channel_params_t *pwm_channel);
Status_t    BSP_PWM_Set_Duty        (pwm_channel_params_t *pwm_channel, float percent);
Status_t    BSP_PWM_Stop            (pwm_channel_params_t *pwm_channel, uint32_t gpio_state);
Status_t    BSP_PWM_Pause           (pwm_channel_params_t *pwm_channel);
Status_t    BSP_PWM_Resume          (pwm_channel_params_t *pwm_channel);


uint32_t    BSP_GetTick_ms          ();
void        Hard_Fault_Handler      ();

#endif