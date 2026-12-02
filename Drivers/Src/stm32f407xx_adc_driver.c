/*
 * stm32f407xx_adc_driver.c
 *
 *  Created on: Nov 11, 2026
 *      Author: gilsh
 */

#include "stm32f407xx_adc_driver.h"
#define MOISTURE_DRY_VAL	4095U
#define MOISTURE_WET_VAL	2680U

void ADC_PeriClockControl(ADC_RegDef_t *pADCx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pADCx == ADC1)
		{
			ADC1_PCLK_EN();
		}
		else if (pADCx == ADC2)
		{
			ADC2_PCLK_EN();
		}
		else if (pADCx == ADC3)
		{
			ADC3_PCLK_EN();
		}
	}
	else
	{
		if(pADCx == ADC1)
		{
			ADC1_PCLK_DI();
		}
		else if (pADCx == ADC2)
		{
			ADC2_PCLK_DI();
		}
		else if (pADCx == ADC3)
		{
			ADC3_PCLK_DI();
		}
	}
}


void ADC_Init(ADC_Handle_t *pADCHandle)
{
	/*
	 * choose conversion type
	 */
	// 1. clear bit 1
	pADCHandle->pADCx->CR2 &= ~(1 << 1);

	// 2. shift user's choice into bit 1
	pADCHandle->pADCx->CR2 |= (pADCHandle->ADC_Config.ADC_ConversionType << 1);


	/*
	 *	choose left or right data alignment
	 */
	// 1. clear bit 11
	pADCHandle->pADCx->CR2 &= ~(1 << 11);
	// 2. shift user's choice into bit 11
	pADCHandle->pADCx->CR2 |= (pADCHandle->ADC_Config.ADC_DataAlignment << 11);

	/*
	 * choose resolution
	 */

	// 1. clear bits 24 and 25
	pADCHandle->pADCx->CR1 &= ~(3 << 24);
	// 2. shift user's choice
	pADCHandle->pADCx->CR1 |= (pADCHandle->ADC_Config.ADC_Resolution << 24);

	/*
	 * choose sample time
	 */
	uint8_t channel = pADCHandle->ADC_Config.ADC_ChannelNumber;
	uint8_t sample_time = pADCHandle->ADC_Config.ADC_SampleTime;
	if (channel < 10)
	{
		pADCHandle->pADCx->SMPR2 &= ~(7 << (channel * 3));
		pADCHandle->pADCx->SMPR2 |= (sample_time << (channel) * 3);
	}
	else if(channel >= 10 && channel <= 18 )
	{
		pADCHandle->pADCx->SMPR1 &= ~(7 << ((channel - 10) * 3));
		pADCHandle->pADCx->SMPR1 |= (sample_time << ((channel - 10) * 3));
	}

	//choose sequence length
	pADCHandle->pADCx->SQR1 &= ~(0x1F << 20);
	pADCHandle->pADCx->SQR1 |= (pADCHandle->ADC_Config.ADC_SequenceLength << 20);

	// assign the channel to the 1st conversion in regular sequence
	pADCHandle->pADCx->SQR3 &= ~(0x1F << 0);
	pADCHandle->pADCx->SQR3 |= (channel << 0);

}


void ADC_ConversionControl(ADC_RegDef_t *pADCx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pADCx->CR2 |= (1 << 0);
	}
	else
	{
		pADCx->CR2 &= ~(1 << 0);
	}
}

uint16_t ADC_ReadData(ADC_RegDef_t *pADC)
{
	// start conversion
	pADC->CR2 |= (1 << 30);

	// wait for end of conversion flag
	while((pADC->SR & (1 << 1)) == 0);

	// return the 12 bit value (reading DR automatically clears EOC)
	return (uint16_t)(pADC->DR & 0x0FFF);
}


