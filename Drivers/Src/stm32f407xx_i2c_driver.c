/*
 * stm32f407xx_i2c_driver.c
 *
 *  Created on: 17 Nov 2026
 *      Author: gilsh
 */

#include "stm32f407xx_i2c_driver.h"

uint16_t AHB_PreScaler[8] = {2,4,8,16,64,128,256,512};
uint8_t APB1_PreScaler[4] = {2, 4, 8, 16};
static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);
static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx);
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);

static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_START);
}

static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 &= ~(1 << I2C_CR1_STOP);
}

static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle)
{
    uint32_t dummy_read;

    dummy_read = pI2CHandle->pI2Cx->SR1;
    dummy_read = pI2CHandle->pI2Cx->SR2;
    (void)dummy_read; // Prevents "unused variable" compiler warning
}

static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
    SlaveAddr = SlaveAddr << 1; // Make room for R/W bit in Bit 0
    SlaveAddr &= ~(1);          // Clear Bit 0 (0 = Write)
    pI2Cx->DR = SlaveAddr;      // Load into Data Register to transmit
}

static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
    SlaveAddr = SlaveAddr << 1; // Make room for R/W bit in Bit 0
    SlaveAddr |= 1;             // Set Bit 0 (1 = Read)
    pI2Cx->DR = SlaveAddr;      // Load into Data Register to transmit
}

void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_EN();
		}
		if(pI2Cx == I2C2)
		{
			I2C2_PCLK_EN();
		}
		if(pI2Cx == I2C3)
		{
			I2C3_PCLK_EN();
		}
	}
	else
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_DI();
		}
		if(pI2Cx == I2C2)
		{
			I2C2_PCLK_DI();
		}
		if(pI2Cx == I2C3)
		{
			I2C3_PCLK_DI();
		}
	}
}

uint32_t RCC_GetPLLOutputClock(void)
{
	return;
}

uint32_t RCC_GetPCLK1Value(void)
{
	uint32_t pclk1,SystemClk;
	uint8_t clksrc, temp, ahbp, apb1p;

	clksrc = (RCC->CFGR >> 2) & 0x3;
	if(clksrc == 0)
	{
		SystemClk = 16000000;
	}
	else if(clksrc == 1)
	{
		SystemClk = 8000000;
	}
	else if(clksrc == 2)
	{
		SystemClk = RCC_GetPLLOutputClock();
	}

	// calculation of AHB prescaler
	temp = ((RCC->CFGR >> 4) & 0xF);

	if(temp < 8)
	{
		ahbp = 1;
	}
	else
	{
		ahbp = AHB_PreScaler[temp - 8];
	}

	// calculation of APB1 prescaler
	temp = ((RCC->CFGR >> 10) & 0x7);

	if(temp < 4)
	{
		apb1p = 1;
	}
	else
	{
		apb1p = APB1_PreScaler[temp - 4];
	}

	pclk1 = (SystemClk / ahbp) / apb1p;

	return pclk1;
}

void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	uint32_t tempreg = 0;
	//ack control bit
	tempreg |= pI2CHandle->I2C_Config.I2C_AckControl << 10;
	pI2CHandle->pI2Cx->CR1 = tempreg;

	// configure the FREQ field of CR2
	tempreg = 0;
	tempreg |= RCC_GetPCLK1Value() / 1000000U;
	pI2CHandle->pI2Cx->CR2 = (tempreg & 0x3F);

	tempreg = 0;
	//program the device own address
	tempreg |= pI2CHandle->I2C_Config.I2C_DeviceAddress << 1;
	tempreg |= (1 << 14);
	pI2CHandle->pI2Cx->OAR1 = tempreg;

	// CCR calculations
	uint16_t ccr_value = 0;
	tempreg = 0;
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		// mode is standard mode
		ccr_value = (RCC_GetPCLK1Value() /( 2 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		tempreg |= (ccr_value & 0xFFF);
	}
	else
	{
		// mode is fast mode
		tempreg |= (1 << 15);
		tempreg |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << 14);
		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2)
		{
			ccr_value = (RCC_GetPCLK1Value() /(3 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}
		else
		{
			ccr_value = (RCC_GetPCLK1Value() /(25 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}
		tempreg |= (ccr_value & 0xFFF);
	}

	pI2CHandle->pI2Cx->CCR = tempreg;

	tempreg = 0;
	// configure TRISE
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		// standard mode rise time calculation
		tempreg = (RCC_GetPCLK1Value() / 1000000U) + 1;
	}
	else
	{
		// fast mode rise time calculation
		tempreg = ((RCC_GetPCLK1Value() * 300) / 1000000000U) + 1;
	}
	// Write to TRISE register
	   pI2CHandle->pI2Cx->TRISE = (tempreg & 0x3F);
}

uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName)
{
	if(pI2Cx->SR1 & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr)
{
	// generate the start condition
	pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_START);

	// wait for SB flag
	while((pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_SB) ) == 0);

	// send the 7 bit slave address with R/W bit = 1(read)
	I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, SlaveAddr);

	while((pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ADDR)) == 0);

	if(Len == 1)
	{
		// disable ACK before clearing ADDR
		I2C_ACKControl(pI2CHandle->pI2Cx, I2C_ACK_DI);

		//clear ADDR flag
		I2C_ClearADDRFlag(pI2CHandle);

		// wait until RXNE (receive buffer not empty) is set
		while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

		I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		*pRxBuffer = pI2CHandle->pI2Cx->DR;
	}

	if (Len > 1)
	{
		// Clear ADDR flag (ACK stays enabled to acknowledge incoming bytes)
		I2C_ClearADDRFlag(pI2CHandle);

		// Read bytes until Len reaches 0
		for (uint32_t i = Len; i > 0; i--)
		{
			// Wait until RXNE is set (a byte has arrived in DR)
			while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

			if (i == 2) // When 2 bytes remain, prepare to end the transfer
			{
				// Disable ACK so the final byte gets a NACK
				I2C_ACKControl(pI2CHandle->pI2Cx, I2C_ACK_DI);

				// Generate STOP condition after the final byte
				I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
			}

			// Read data from DR into buffer and advance pointer
			*pRxBuffer = pI2CHandle->pI2Cx->DR;
			pRxBuffer++;
		}
	}

	// Re-enable ACK if it was enabled in the handle config
	if (pI2CHandle->I2C_Config.I2C_AckControl == I2C_ACK_EN)
	{
		I2C_ACKControl(pI2CHandle->pI2Cx, I2C_ACK_EN);
	}
}

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxbuffer, uint8_t Len, uint8_t SlaveAddr)
{

	// generate the start condition
	pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_START);

	// wait for SB flag
	while((pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_SB) ) == 0);

	// construct and send the slave address
	// dummy variable
	uint8_t SlaveAddr_With_RW = SlaveAddr;
	// shift the 7 bit address by 1 to make room for the R/W bit
	SlaveAddr_With_RW = SlaveAddr_With_RW << 1;
	// clear the 0th bit to write
	SlaveAddr_With_RW &= ~(1 << 0);

	// write the constructed 8 bit value into data register
	pI2CHandle->pI2Cx->DR = SlaveAddr_With_RW;

	// wait for ADDR flag
	while((pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ADDR)) == 0);

	// clear ADDR flag according to the reference manual
	uint32_t dummy_read = pI2CHandle->pI2Cx->SR1;
	dummy_read = pI2CHandle->pI2Cx->SR2;
	// cast to void to prevent the compiler from complaining about an unused variable
	(void)dummy_read;

	// send the payload data bytes
	while(Len > 0)
	{
		while((pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE) )== 0);
		pI2CHandle->pI2Cx->DR = *pTxbuffer;
		pTxbuffer++;
		Len--;
	}

	// Wait for TXE to be set
	while( (pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE)) == 0 );

	// Wait for BTF to be set
	while( (pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_BTF)) == 0 );

	// generate stop condition
	pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}


void I2C_PEControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pI2Cx->CR1 |= (1 << I2C_CR1_PE);
	}
	else
	{
		pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
	}
}

void I2C_ACKControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pI2Cx->CR1 |= (1 << I2C_CR1_ACK);
	}
	else
	{
		pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
	}
}

