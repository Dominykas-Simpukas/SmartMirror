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