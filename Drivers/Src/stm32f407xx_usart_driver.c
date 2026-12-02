/*
 * stm32f407xx_usart_driver.c
 *
 *  Created on: 8 Nov 2026
 *      Author: gilsh
 */
#include <stdint.h>
#include "stm32f407xx_usart_driver.h"

void USART_PeriClockControl(USART_RegDef_t *pUSART, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pUSART == USART2)
		{
			USART2_PCLK_EN();
		}
	}
	else
	{
		if(pUSART == USART2)
		{
			USART2_PCLK_DI();
		}
	}
}

void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate)
{
	uint32_t pclk = 16000000U;
	uint32_t usartdiv, mantissa, fraction;
	uint32_t tempreg = 0;

	if(pUSARTx->CR1 & (1 << 15))
	{
		// over8 =  1 oversampling by 8
		usartdiv = ((25 * pclk) / (2 * BaudRate));
	}
	else
	{
		// over8 =  0 oversampling by 16
		usartdiv = ((25 * pclk) / (4 * BaudRate));
	}

	// extract the mantissa part
	mantissa = usartdiv / 100;
	tempreg |= (mantissa << 4);

	// extract fractional part
	fraction = (usartdiv - (mantissa * 100));

	if(pUSARTx->CR1 & (1 << 15))
	{
		fraction = (((fraction * 8) + 50) / 100) & ((uint8_t)0x07);
	}
	else
	{
		fraction = (((fraction * 16) + 50) / 100) & ((uint8_t)0x0F);
	}

	tempreg |= fraction;
	pUSARTx->BRR = tempreg;
}
void USART_Init(USART_Handle_t *pUSARTHandle)
{
	// enable the USART
	pUSARTHandle->pUSART->CR1 &= ~(1 << 13);

	// configure mode
	if(pUSARTHandle->USART_PinConfig.USART_Mode == USART_MODE_ONLY_TX)
	{
		pUSARTHandle->pUSART->CR1 &= ~(1 << 2);
		pUSARTHandle->pUSART->CR1 |= (1 << 3);
	}
	else if(pUSARTHandle->USART_PinConfig.USART_Mode == USART_MODE_ONLY_RX)
	{
		pUSARTHandle->pUSART->CR1 &= ~(1 << 3);
		pUSARTHandle->pUSART->CR1 |= (1 << 2);
	}
	else if(pUSARTHandle->USART_PinConfig.USART_Mode == USART_MODER_TXRX)
	{
		pUSARTHandle->pUSART->CR1 |= (1 << 3);
		pUSARTHandle->pUSART->CR1 |= (1 << 2);
	}

	// configure parity
	if(pUSARTHandle->USART_PinConfig.USART_ParityControl == USART_PARITY_DISABLE)
	{
		pUSARTHandle->pUSART->CR1 &= ~(1 << 10);
	}
	else if(pUSARTHandle->USART_PinConfig.USART_ParityControl == USART_PARITY_EN_EVEN)
	{
		pUSARTHandle->pUSART->CR1 |= (1 << 10);
		pUSARTHandle->pUSART->CR1 &= ~(1 << 9);
	}
	else if(pUSARTHandle->USART_PinConfig.USART_ParityControl == USART_PARITY_EN_ODD)
	{
		pUSARTHandle->pUSART->CR1 |= (1 << 10);
		pUSARTHandle->pUSART->CR1 |= (1 << 9);
	}

	// configure word length
	pUSARTHandle->pUSART->CR1 &= ~(1 << 12);
	pUSARTHandle->pUSART->CR1 |= (pUSARTHandle->USART_PinConfig.USART_WordLength << 12);

	// configure number of stop bits
	pUSARTHandle->pUSART->CR2 &= ~(0x3 << 12);
	pUSARTHandle->pUSART->CR2 |= (pUSARTHandle->USART_PinConfig.USART_NoOfStopBits << 12);

	// configure hardware flow control
	if(pUSARTHandle->USART_PinConfig.USART_HWFlowControl == USART_HW_FLOW_CTRL_NONE)
	{
		pUSARTHandle->pUSART->CR3 &= ~(1 << 8);
		pUSARTHandle->pUSART->CR3 &= ~(1 << 9);
	}
	else if(pUSARTHandle->USART_PinConfig.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS)
	{
		pUSARTHandle->pUSART->CR3 &= ~(1 << 8);
		pUSARTHandle->pUSART->CR3 |= (1 << 9);
	}
	else if(pUSARTHandle->USART_PinConfig.USART_HWFlowControl == USART_HW_FLOW_CTRL_RTS)
	{
		pUSARTHandle->pUSART->CR3 |= (1 << 8);
		pUSARTHandle->pUSART->CR3 &= ~(1 << 9);
	}
	else if(pUSARTHandle->USART_PinConfig.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS_RTS)
	{
		pUSARTHandle->pUSART->CR3 |= (1 << 8);
		pUSARTHandle->pUSART->CR3 |= (1 << 9);
	}

	// configure baud rate
	USART_SetBaudRate(pUSARTHandle->pUSART, pUSARTHandle->USART_PinConfig.USART_Baud);

	pUSARTHandle->pUSART->CR1 |= (1 << 13);
}


void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t len)
{
	for(uint32_t i = 0; i < len; i++)
	{
		while((pUSARTHandle->pUSART->SR &  (1 << 7)) == 0);
		pUSARTHandle->pUSART->DR = (*pTxBuffer & (uint8_t)0XFF);
		pTxBuffer++;
	}

	while((pUSARTHandle->pUSART->SR &  (1 << 6)) == 0);
}


