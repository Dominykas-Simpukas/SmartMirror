#include "BSP.h"

/*DEFINES*/

/*MACROS*/

/*VARIABLES*/


/*FUNCTIONS*/
Status_t BSP_GPIO_init (gpio_num_t pin_number)
{
    if (pin_number > GPIO_NUM_MAX || pin_number < GPIO_NUM_NC)
    {
        return STATUS_ERROR;
    }

    gpio_config_t GPIO_pin_configs = 
    {
        .intr_type      = GPIO_INTR_DISABLE,
        .mode           = GPIO_MODE_OUTPUT,
        .pin_bit_mask   = (1ULL << pin_number),
        .pull_down_en   = GPIO_PULLDOWN_DISABLE,
        .pull_up_en     = GPIO_PULLUP_DISABLE
    };

    if (gpio_config(&GPIO_pin_configs) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    return STATUS_OK;
}

Status_t BSP_GPIO_Set (gpio_num_t pin_number)
{
    if (gpio_set_level(pin_number, 1) != STATUS_OK)
    {
        return STATUS_ERROR;
    }

    return STATUS_OK;
}

Status_t    BSP_GPIO_Reset  (gpio_num_t pin_number)
{
    if (gpio_set_level(pin_number, 0) != STATUS_OK)
    {
        return STATUS_ERROR;
    }

    return STATUS_OK;
}

int    BSP_Get_GPIO_State  (gpio_num_t pin_number)
{
    return gpio_get_level(pin_number);
}

Status_t BSP_PWM_Init (ledc_timer_config_t *pwm_timer_parameters, ledc_channel_config_t *pwm_parameters)
{

    //check params
    if (pwm_timer_parameters == NULL)
    {
        return STATUS_ERROR;
    }

    //first configure PWM timer 
    if (ledc_timer_config(pwm_timer_parameters) != ESP_OK)
    {
        return STATUS_ERROR;
    } 

    //second configure PWM channel
    if (ledc_channel_config(pwm_parameters) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    //stop PWM generation 
    if (ledc_stop(pwm_timer_parameters->speed_mode, pwm_parameters->channel, 0) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    return STATUS_OK;
}

Status_t BSP_PWM_Start_Duty (pwm_channel_params_t *pwm_channel, uint32_t duty_cycle)
{
    //check params
    if (pwm_channel == NULL)
    {
        return STATUS_ERROR;
    }

    if (ledc_set_duty(pwm_channel->speed_mode, pwm_channel->channel, duty_cycle) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    if (ledc_update_duty(pwm_channel->speed_mode, pwm_channel->channel) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    return STATUS_OK;
}

Status_t BSP_PWM_Pause (pwm_channel_params_t *pwm_channel)
{
   //check params
    if (pwm_channel == NULL)
    {
        return STATUS_ERROR;
    }
    
    if(ledc_timer_pause(pwm_channel->speed_mode, pwm_channel->timer) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    return STATUS_OK;
}

Status_t BSP_PWM_Resume (pwm_channel_params_t *pwm_channel)
{
    //check params
    if (pwm_channel == NULL)
    {
        return STATUS_ERROR;
    }
    
    if(ledc_timer_resume(pwm_channel->speed_mode, pwm_channel->timer) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    return STATUS_OK;
}

// uint32_t BSP_GetTick_ms ()
// {
//     return (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS)
// }