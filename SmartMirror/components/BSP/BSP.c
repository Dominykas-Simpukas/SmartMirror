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

Status_t BSP_GPIO_deinit (gpio_num_t pin_number)
{
    if (gpio_reset_pin(pin_number) != ESP_OK)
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

Status_t BSP_PWM_Init (pwm_channel_params_t *pwm_channel)
{

    //check params
    if (pwm_channel == NULL)
    {
        return STATUS_ERROR;
    }

    //first configure PWM timer 
    if (ledc_timer_config(&(pwm_channel->clock_config)) != ESP_OK)
    {
        return STATUS_ERROR;
    } 

    //second configure PWM channel
    if (ledc_channel_config(&(pwm_channel->gpio_config)) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    return STATUS_OK;
}

Status_t BSP_PWM_deinit (pwm_channel_params_t *pwm_channel)
{
    //check params
    if (pwm_channel == NULL)
    {
        return STATUS_ERROR;
    }

    //stop ledc timer
    if(BSP_PWM_Stop(pwm_channel, 0) != STATUS_OK)
    {
        return STATUS_ERROR;
    }

    //set deeconfigure flag
    pwm_channel->clock_config.deconfigure = true;

    //deconfigure PWM timer
    if (ledc_timer_config(&(pwm_channel->clock_config)) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    if (gpio_reset_pin(pwm_channel->gpio_config.gpio_num) != ESP_OK)
    {
       return STATUS_ERROR; 
    }

    return STATUS_OK;
}

Status_t BSP_PWM_Set_Duty (pwm_channel_params_t *pwm_channel, float percent)
{
    //check params
    if (pwm_channel == NULL)
    {
        return STATUS_ERROR;
    }

    //convert to digits
    uint32_t max_value = (1 << pwm_channel->clock_config.duty_resolution) - 1;
    uint32_t duty_cycle = (uint32_t)((percent / 100.0f) * max_value);
    
    if (ledc_set_duty(pwm_channel->clock_config.speed_mode, pwm_channel->gpio_config.channel, duty_cycle) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    if (ledc_update_duty(pwm_channel->clock_config.speed_mode, pwm_channel->gpio_config.channel) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    return STATUS_OK;
}

Status_t BSP_PWM_Stop (pwm_channel_params_t *pwm_channel, uint32_t gpio_state)
{
    //stop PWM generation 
    if (ledc_stop(pwm_channel->clock_config.speed_mode, pwm_channel->gpio_config.channel, gpio_state) != ESP_OK)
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
    
    if(ledc_timer_pause(pwm_channel->clock_config.speed_mode, pwm_channel->clock_config.timer_num) != ESP_OK)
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
    
    if(ledc_timer_resume(pwm_channel->clock_config.speed_mode, pwm_channel->clock_config.timer_num) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    return STATUS_OK;
}

Status_t BSP_PWM_Pin_Set (uint32_t gpio_pin_number, pwm_channel_params_t *pwm_channel)
{
    //check params
    if (pwm_channel == NULL)
    {
        return STATUS_ERROR;
    }
    
    if(ledc_set_pin(gpio_pin_number, pwm_channel->clock_config.speed_mode, pwm_channel->clock_config.timer_num) != ESP_OK)
    {
        return STATUS_ERROR;
    }

    return STATUS_OK;
}

// uint32_t BSP_GetTick_ms ()
// {
//     return (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS)
// }


void Hard_Fault_Handler()
{
    while(1)
    {
        printf("ERROR\n\r");
        vTaskDelay(pdMS_TO_TICKS(1000));  // 1 second
    }
}