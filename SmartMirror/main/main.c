#include <stdio.h>
#include "I2S_driver.h"
#include "LED_driver.h"
#include "SYSTEM_types.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_GPIO_PIN_NUMBER 32

void Hard_Fault_Handler();

void app_main(void)
{
    printf("Main is running on %d core\n\r", xPortGetCoreID());

    
    if (LED_Driver_Init_LED(LED_GPIO_PIN_NUMBER) != STATUS_OK)
    {
        Hard_Fault_Handler();
    }

    while(1)
    {
        printf("Toggling LED\n\r");
        if (LED_Driver_Toggle_LED() != STATUS_OK)
        {
            Hard_Fault_Handler();
        }

        vTaskDelay(pdMS_TO_TICKS(1000));  // 1 second
    }
}

void Hard_Fault_Handler()
{
    while(1)
    {
        printf("ERROR\n\r");
        vTaskDelay(pdMS_TO_TICKS(1000));  // 1 second
    }
}