/*
 * stm32f407xx_adc_driver.h
 *
 *  Created on: Nov 11, 2026
 *      Author: gilsh
 */

#ifndef INC_STM32F407XX_ADC_DRIVER_H_
#define INC_STM32F407XX_ADC_DRIVER_H_
#include "stm32f407xx.h"

// configuration structure
typedef struct
{
	uint8_t ADC_ConversionType; // single or continuous conversion
	uint8_t ADC_DataAlignment; // left or right data alignment
	uint8_t ADC_Resolution;		// sets the conversion resolution
	uint8_t ADC_ChannelNumber;	// choose the channel number
	uint8_t ADC_SampleTime;		// sets the sample time
	uint8_t ADC_SequenceLength; // determines sequence length
}ADC_Config_t;


// handle structure
typedef struct
{
	ADC_RegDef_t *pADCx;
	ADC_Config_t ADC_Config;
}ADC_Handle_t;

// conversion type macros
#define ADC_SING_CONV		0
#define ADC_CONT_CONV		1


// data alignment macros
#define ADC_RIGHT_ALIGN		0
#define ADC_LEFT_ALIGN		1

// conversion resolution macros
#define ADC_RES_12BIT		0
#define ADC_RES_10BIT		1
#define ADC_RES_8BIT		2
#define ADC_RES_6BIT		3

// sample time macros
#define ADC_SMPTIME_3CYC		0
#define ADC_SMPTIME_15CYC		1
#define ADC_SMPTIME_28CYC		2
#define ADC_SMPTIME_56CYC		3
#define ADC_SMPTIME_84CYC		4
#define ADC_SMPTIME_112CYC		5
#define ADC_SMPTIME_144CYC		6
#define ADC_SMPTIME_480CYC		7


// sequence length macros
#define ADC_CHSEQ_LEN1			0
#define ADC_CHSEQ_LEN2			1
#define ADC_CHSEQ_LEN3			2
#define ADC_CHSEQ_LEN4			3
#define ADC_CHSEQ_LEN5			4
#define ADC_CHSEQ_LEN6			5
#define ADC_CHSEQ_LEN7			6
#define ADC_CHSEQ_LEN8			7
#define ADC_CHSEQ_LEN9			8
#define ADC_CHSEQ_LEN10			9
#define ADC_CHSEQ_LEN11			10
#define ADC_CHSEQ_LEN12			11
#define ADC_CHSEQ_LEN13			12
#define ADC_CHSEQ_LEN14			13
#define ADC_CHSEQ_LEN15			14
#define ADC_CHSEQ_LEN16			15

// sample channel number options
#define ADC_CH_0			0
#define ADC_CH_1			1
#define ADC_CH_2			2
#define ADC_CH_3			3
#define ADC_CH_4			4
#define ADC_CH_5			5
#define ADC_CH_6			6
#define ADC_CH_7			7
#define ADC_CH_8			8
#define ADC_CH_9			9
#define ADC_CH_10			10
#define ADC_CH_11			11
#define ADC_CH_12			12
#define ADC_CH_13			13
#define ADC_CH_14			14
#define ADC_CH_15			15
#define ADC_CH_16			16
#define ADC_CH_17			17
#define ADC_CH_18			18

void ADC_PeriClockControl(ADC_RegDef_t *pADCx, uint8_t EnorDi);
void ADC_ConversionControl(ADC_RegDef_t *pADCx, uint8_t EnorDi);
void ADC_Init(ADC_Handle_t *pADCHandle);
uint16_t ADC_ReadData(ADC_RegDef_t *pADC);
#endif /* INC_STM32F407XX_ADC_DRIVER_H_ */
