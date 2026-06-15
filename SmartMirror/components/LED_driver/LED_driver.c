#include <stdio.h>
#include <string.h>
#include "LED_driver.h"

/*DEFINES*/

/*MACROS*/

/*VARIABLES*/
static pwm_channel_params_t	LedPwmChannelConfig = {};
static gpio_num_t			LedGpioNumber 	= -1;
static bool 				LEDState 		= false;
static LED_Strip_Modes_t 	LedStripMode   	= None;

/*FUNCTIONS*/
Status_t LED_Driver_Init_LED (pwm_channel_params_t *pwm_parameters)
{
	//check if gpio number is not out of bounds
		if (pwm_parameters->gpio_config.gpio_num > GPIO_NUM_MAX || pwm_parameters->gpio_config.gpio_num < GPIO_NUM_NC)
		{
			return STATUS_ERROR;
		}

		if (pwm_parameters == NULL)
		{
			return STATUS_ERROR;
		}

	//set LED variable to pin
	LedGpioNumber = pwm_parameters->gpio_config.gpio_num;
	memcpy(&LedPwmChannelConfig, pwm_parameters, sizeof(pwm_channel_params_t));

	return STATUS_OK;
}

Status_t LED_Driver_Deinit_LED (void)
{
	if (BSP_PWM_deinit(&LedPwmChannelConfig) != STATUS_OK)
	{
		return STATUS_ERROR;
	}

	if (BSP_GPIO_deinit(LedPwmChannelConfig.gpio_config.gpio_num) != STATUS_OK)
	{
		return STATUS_ERROR;
	}

	memset(&LedPwmChannelConfig, 0, sizeof(pwm_channel_params_t));
	LedGpioNumber 	= -1;

	return STATUS_OK;
}

LED_Strip_Modes_t LED_Driver_Get_Current_Mode (void)
{
	return LedStripMode;
}

Status_t LED_Driver_Switch_To_PWM_Mode (void)
{
	if (LedStripMode == PWM)
	{
		return STATUS_ERROR_1;
	}

	//deinit GPIO 
	if (LedStripMode == GPIO)
	{
		if (BSP_GPIO_deinit(LedGpioNumber) != STATUS_OK)
		{
			return STATUS_ERROR;
		}
	}

	//init pwm
	if (BSP_PWM_Init(&LedPwmChannelConfig) != STATUS_OK)
	{
		return STATUS_ERROR;
	}

	return STATUS_OK;
}

Status_t LED_Driver_Switch_To_GPIO_Mode (void)
{
	if (LedStripMode == GPIO)
	{
		return STATUS_ERROR_1;
	}

	//deinit PWM 
	if (LedStripMode == PWM)
	{
		if (BSP_PWM_deinit(&LedPwmChannelConfig) != STATUS_OK)
		{
			return STATUS_ERROR;
		}
	}

	//init pwm
	if (BSP_GPIO_init(LedGpioNumber) != STATUS_OK)
	{
		return STATUS_ERROR;
	}

	return STATUS_OK;
}

Status_t LED_Driver_GPIO_Set_LED (void)
{
	LEDState = true;
	return BSP_GPIO_Set(LedGpioNumber);
}

Status_t LED_Driver_GPIO_Reset_LED (void)
{
	LEDState = false;
	return BSP_GPIO_Reset(LedGpioNumber);
}

Status_t LED_Driver_GPIO_Toggle_LED (void)
{
	if (LEDState == true)
	{
		LEDState = false;
		return BSP_GPIO_Set(LedGpioNumber);
	}

	LEDState = true;
	return BSP_GPIO_Reset(LedGpioNumber);
}

int LED_Driver_GPIO_Get_State_LED (void)
{
	return LEDState;
}

Status_t LED_Driver_PWM_Set_Duty_Cycle (float percent)
{
	return BSP_PWM_Set_Duty(&LedPwmChannelConfig, percent);
}




