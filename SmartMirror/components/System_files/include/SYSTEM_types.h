#ifndef SYSTEM_TYPES_H
#define   SYSTEM_TYPES_H

/*INCLUDES*/

/*DEFINES*/

/*MACROS*/

/*TYPES*/
typedef enum Status_t
{
    STATUS_TIMEOUT = -1,
    STATUS_OK = 0,
    STATUS_BUSY = 1,
    STATUS_ERROR = 2,
    STATUS_ERROR_1 = 3,
    STATUS_ERROR_2,
    STATUS_ERROR_3,
    STATUS_ERROR_4,
    STATUS_ERROR_5 

    
} Status_t;

typedef enum LED_Strip_Modes_t
{
    GPIO = 0,
    PWM,
    None
} LED_Strip_Modes_t;

#endif