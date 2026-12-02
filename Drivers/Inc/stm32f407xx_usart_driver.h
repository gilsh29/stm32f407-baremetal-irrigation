/*
 * stm32f407xx_usart_driver.h
 *
 *  Created on: 8 Nov 2026
 *      Author: gilsh
 */

#include "stm32f407xx.h"

#ifndef STM32F407XX_USART_DRIVER_H_
#define STM32F407XX_USART_DRIVER_H_

// usart configuration structure
typedef struct
{
	uint8_t USART_Mode;
	uint8_t USART_ParityControl;
	uint8_t USART_WordLength;
	uint8_t USART_NoOfStopBits;
	uint32_t USART_Baud;
	uint8_t USART_HWFlowControl;
}USART_ConfigReg_t;

// usart handle structure
typedef struct
{
	USART_RegDef_t *pUSART;
	USART_ConfigReg_t USART_PinConfig;
}USART_Handle_t ;

// mode selection options
#define USART_MODE_ONLY_TX 	0
#define USART_MODE_ONLY_RX	1
#define USART_MODER_TXRX	2

// parity select options
#define USART_PARITY_DISABLE	0
#define USART_PARITY_EN_EVEN	1
#define USART_PARITY_EN_ODD		2

// word length options
#define USART_WORDLEN_8BITS		0
#define USART_WORDLEN_9BITS		1

// number of stop bits
#define USART_STOPBITS_1 		0
#define USART_STOPBITS_0_5   	1
#define USART_STOPBITS_2     	2
#define USART_STOPBITS_1_5   	3

// hardware flow selections
#define USART_HW_FLOW_CTRL_NONE    	0
#define USART_HW_FLOW_CTRL_CTS    	1
#define USART_HW_FLOW_CTRL_RTS    	2
#define USART_HW_FLOW_CTRL_CTS_RTS	3

// function definitions
void USART_PeriClockControl(USART_RegDef_t *pUSART, uint8_t EnorDi);
void USART_Init(USART_Handle_t *pUSARTHandle);
void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate);
void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t len);


#endif /* STM32F407XX_USART_DRIVER_H_ */

