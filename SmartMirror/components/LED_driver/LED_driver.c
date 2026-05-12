#include <stdio.h>
#include "LED_driver.h"

/*DEFINES*/

/*MACROS*/

/*VARIABLES*/
static gpio_num_t	LedGpioNumber = -1;
static bool 		LEDState = false;

/*FUNCTIONS*/

Status_t LED_Driver_Init_LED  (gpio_num_t pin_number)
{
	//check if gpio number is not out of bounds
	if (pin_number > GPIO_NUM_MAX || pin_number < GPIO_NUM_NC)
	{
		return STATUS_ERROR;
	}

	//set LED variable to pin
	LedGpioNumber = pin_number;

	//init LED GPIO
	return BSP_GPIO_init(LedGpioNumber);
}

Status_t LED_Driver_Set_LED (void)
{
	LEDState = true;
	return BSP_GPIO_Set(LedGpioNumber);
}

Status_t LED_Driver_Reset_LED (void)
{
	LEDState = false;
	return BSP_GPIO_Reset(LedGpioNumber);
}

Status_t LED_Driver_Toggle_LED (void)
{
	if (LEDState == true)
	{
		LEDState = false;
		return BSP_GPIO_Set(LedGpioNumber);
	}
	
	LEDState = true;
	return BSP_GPIO_Reset(LedGpioNumber);
}

int LED_Driver_Get_State_LED (void)
{
	return BSP_Get_GPIO_State(LedGpioNumber);
}