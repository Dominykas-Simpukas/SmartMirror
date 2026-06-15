#include <stdio.h>
#include "LED_driver.h"
#include "SYSTEM_types.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/*DEFINES*/
#define LED_GPIO_PIN_NUMBER 32

/*VARIABLES*/
static ledc_timer_config_t pwm_clock_config = {
    .speed_mode         = LEDC_HIGH_SPEED_MODE,
    .duty_resolution    = LEDC_TIMER_10_BIT,
    .timer_num          = LEDC_TIMER_0,
    .freq_hz            = 1000,
    .clk_cfg            = LEDC_USE_APB_CLK,
    .deconfigure        = 0
 };

 static ledc_channel_config_t pwm_gpio_config = 
 {
    .gpio_num   = LED_GPIO_PIN_NUMBER,
    .speed_mode = LEDC_HIGH_SPEED_MODE,
    .channel    = LEDC_CHANNEL_0,
    .intr_type  = LEDC_INTR_DISABLE,
    .timer_sel  = LEDC_TIMER_0,
    .duty       = 511,
    .sleep_mode = LEDC_SLEEP_MODE_KEEP_ALIVE
 };

/*FUNCTIONS*/


void app_main(void)
{
    printf("Main is running on %d core\n\r", xPortGetCoreID());

    pwm_channel_params_t led_params = {.clock_config = pwm_clock_config, .gpio_config = pwm_gpio_config};

    while (500 > xTaskGetTickCount())
    {
        printf("PWM starts in %ld\n\r", xTaskGetTickCount());
    }

    LED_Driver_Init_LED(&led_params);
    
    LED_Driver_Switch_To_PWM_Mode();

    while(1)
    {
       LED_Driver_PWM_Set_Duty_Cycle(100);
       vTaskDelay(pdMS_TO_TICKS(1000));
       LED_Driver_PWM_Set_Duty_Cycle(50);
       vTaskDelay(pdMS_TO_TICKS(1000));
       LED_Driver_PWM_Set_Duty_Cycle(0);
       vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
