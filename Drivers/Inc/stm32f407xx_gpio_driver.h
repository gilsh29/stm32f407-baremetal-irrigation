/*
 * stm32f407xx_gpio_driver.h
 *
 *  Created on: 8 Nov 2026
 *      Author: gilsh
 */

#ifndef STM32F407XX_GPIO_DRIVER_H_
#define STM32F407XX_GPIO_DRIVER_H_

#include "stm32f407xx.h"
#include <stdint.h>

// #### pin configuration structure ####
typedef struct
{
	uint8_t GPIO_PinNumber;
	uint8_t GPIO_PinMode;
	uint8_t GPIO_PinSpeed;
	uint8_t GPIO_OPType;
	uint8_t GPIO_PinPuPdControl;
	uint8_t GPIO_PinAltFunMode;
}GPIO_PinConfig_t;

// #### pin handle structure ###
typedef struct
{
    GPIO_RegDef_t *pGPIOx;             // Holds the base address
    GPIO_PinConfig_t GPIO_PinConfig;   // Holds the settings form you filled out
} GPIO_Handle_t;

// GPIO mode options
#define GPIO_INPUT_MODE		0
#define GPIO_OUTPUT_MODE	1
#define GPIO_ALTFUN_MODE	2
#define GPIO_ANALOG_MODE	3

// GPIO output type options
#define GPIO_OTYPE_PP		0
#define GPIO_OTYPE_OD		1

// GPIO output speed options
#define GPIO_SPEED_LOW		0
#define GPIO_SPEED_MID		1
#define GPIO_SPEED_HIGH		2
#define GPIO_SPEED_VHIGH	3

// GPIO pull up/ pull down options
#define GPIO_NOPUPD		0
#define GPIO_PU			1
#define GPIO_PD			2
#define GPIO_RESERVED	3

// GPIO pin numbers
#define GPIO_PIN_NO_0		0
#define GPIO_PIN_NO_1		1
#define GPIO_PIN_NO_2		2
#define GPIO_PIN_NO_3		3
#define GPIO_PIN_NO_4		4
#define GPIO_PIN_NO_5		5
#define GPIO_PIN_NO_6		6
#define GPIO_PIN_NO_7		7
#define GPIO_PIN_NO_8		8
#define GPIO_PIN_NO_9		9
#define GPIO_PIN_NO_10		10
#define GPIO_PIN_NO_11		11
#define GPIO_PIN_NO_12		12
#define GPIO_PIN_NO_13		13
#define GPIO_PIN_NO_14		14
#define GPIO_PIN_NO_15		15

// Alt function mode macros
#define GPIO_AF_MODE_0		0
#define GPIO_AF_MODE_1		1
#define GPIO_AF_MODE_2		2
#define GPIO_AF_MODE_3		3
#define GPIO_AF_MODE_4		4
#define GPIO_AF_MODE_5		5
#define GPIO_AF_MODE_6		6
#define GPIO_AF_MODE_7		7
#define GPIO_AF_MODE_8		8
#define GPIO_AF_MODE_9		9
#define GPIO_AF_MODE_10		10
#define GPIO_AF_MODE_11		11
#define GPIO_AF_MODE_12		12
#define GPIO_AF_MODE_13		13
#define GPIO_AF_MODE_14		14
#define GPIO_AF_MODE_15		15



void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi);
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value);
#endif /* STM32F407XX_GPIO_DRIVER_H_ */
