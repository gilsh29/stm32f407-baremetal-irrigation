/*
 * stm32f407xx_gpio_driver.c
 *
 *  Created on: 8 Nov 2026
 *      Author: gilsh
 */

#include "stm32f407xx_gpio_driver.h"

void GPIO_PeriClockControl(GPIO_RegDef_t *gpio, uint8_t EnorDi)
{
	if (EnorDi == ENABLE)
	{
		if (gpio == GPIOA)
		{
			GPIOA_PCLK_EN();
		}
		else if (gpio == GPIOB)
		{
			GPIOB_PCLK_EN();
		}
		else if(gpio == GPIOC)
		{
			GPIOC_PCLK_EN();
		}
		else if (gpio == GPIOD)
		{
			GPIOD_PCLK_EN();
		}
		else if (gpio == GPIOE)
		{
			GPIOE_PCLK_EN();
		}
		else if (gpio == GPIOF)
		{
			GPIOF_PCLK_EN();
		}
		else if (gpio == GPIOG)
		{
			GPIOG_PCLK_EN();
		}
		else if(gpio == GPIOH)
		{
			GPIOH_PCLK_EN();
		}
		else if(gpio == GPIOI)
		{
			GPIOI_PCLK_EN();
		}
	}
	else
	{
		if (gpio == GPIOA)
		{
			GPIOA_PCLK_EN();
		}
		else if (gpio == GPIOB)
		{
			GPIOB_PCLK_EN();
		}
		else if(gpio == GPIOC)
		{
			GPIOC_PCLK_EN();
		}
		else if (gpio == GPIOD)
		{
			GPIOD_PCLK_EN();
		}
		else if (gpio == GPIOE)
		{
			GPIOE_PCLK_EN();
		}
		else if (gpio == GPIOF)
		{
			GPIOF_PCLK_EN();
		}
		else if (gpio == GPIOG)
		{
			GPIOG_PCLK_EN();
		}
		else if(gpio == GPIOH)
		{
			GPIOH_PCLK_EN();
		}
		else if(gpio == GPIOI)
		{
			GPIOI_PCLK_EN();
		}
	}
}

void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
	uint8_t pin_num = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber;

	// configure the pin mode
	pGPIOHandle->pGPIOx->MODER &= ~(0x3 << (pin_num * 2)); // reset pin
	pGPIOHandle->pGPIOx->MODER |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (pin_num * 2));

	//configure the ouptut type (only applicable if the mode is output)
	pGPIOHandle->pGPIOx->OTYPER &= ~(0x1 << pin_num);
	pGPIOHandle->pGPIOx->OTYPER |= (pGPIOHandle->GPIO_PinConfig.GPIO_OPType << pin_num);

	// configure the pin output speed
	pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3 << (pin_num * 2));
	pGPIOHandle->pGPIOx->OSPEEDR |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << (pin_num * 2));

	// configure the pin pull up / pull down register
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3 << (pin_num * 2));
	pGPIOHandle->pGPIOx->PUPDR |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << (pin_num * 2));

	// configure the pin alternate function register
	if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_ALTFUN_MODE)
	{
		uint8_t af_val = pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode;

		if(pin_num < 8)
		{
			pGPIOHandle->pGPIOx->AFR[0] &= ~(0xF << (pin_num * 4));
			pGPIOHandle->pGPIOx->AFR[0] |= (af_val << (pin_num * 4));
		}
		else
		{
			pGPIOHandle->pGPIOx->AFR[1] &= ~(0xF << ((pin_num % 8) * 4));
			pGPIOHandle->pGPIOx->AFR[1] |= (af_val<< ((pin_num % 8) * 4));

		}
	}
}

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value)
{
    if (Value == 1)
    {
        // Set the corresponding bit in the Output Data Register (ODR)
        pGPIOx->ODR |= (1 << PinNumber);
    }
    else
    {
        // Clear the corresponding bit in the Output Data Register (ODR)
        pGPIOx->ODR &= ~(1 << PinNumber);
    }
}

