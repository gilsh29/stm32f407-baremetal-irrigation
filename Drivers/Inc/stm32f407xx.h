/*
 * stm32f407xx.h
 *
 *  Created on: 8 Nov 2026
 *      Author: gilsh
 */

#ifndef STM32F407XX_H_
#define STM32F407XX_H_

#include <stdint.h>

// #### Base addresses of memories ####
#define SRAM1_BASE		0x20000000U
#define SRAM2_BASE		0x2001C000U
#define FLASH_BASE		0x08000000U
#define ROM_BASE		0x1FFF0000U
#define SRAM_BASE		SRAM1_BASE

// #### Peipherals and bus addresses ####
#define PERIPH_BASE				0x40000000U
#define APB1PERIPH_BASE			PERIPH_BASE
#define APB2PERIPH_BASE			0x40010000U
#define AHB1PERIPH_BASE			0x40020000U
#define AHB2PERIPH_BASE			0x50000000U

//#### base addresses of specific peripherals
// RCC (Reset and Clock control) sits on AHB1 bus
#define RCC_BASE		0x40023800U

// GPIO's sit on AHB1 bus
#define GPIOA_BASE		0x40020000U
#define GPIOB_BASE		0x40020400U
#define GPIOC_BASE		0x40020800U
#define GPIOD_BASE		0x40020C00U
#define GPIOE_BASE		0x40021000U
#define GPIOF_BASE		0x40021400U
#define GPIOG_BASE		0x40021800U
#define GPIOH_BASE		0x40021C00U
#define GPIOI_BASE		0x40022000U
#define GPIOJ_BASE		0x40022400U
#define GPIOK_BASE		0x40022800U

// USART2, sits on APB1 bus
#define USART2_BASE		0x40004400U

// ADC addresses
#define ADC1_BASE				0x40012000U
#define ADC2_BASE				0x40012100U
#define ADC3_BASE				0x40012200U
#define ADC_COMMON_REG_BASE		0x40012300U

// I2C addresses, sit on APB1 bus
#define I2C1_BASE				0x40005400U
#define I2C2_BASE				0x40005800U
#define I2C3_BASE				0x40005C00U


//#### Peripheral Register Definition Structures
typedef struct
{
	volatile uint32_t MODER;   		//offset 0x00	port mode register
	volatile uint32_t OTYPER;   	//offset 0x04	port output type
	volatile uint32_t OSPEEDR;   	//offset 0x08	port output speed register
	volatile uint32_t PUPDR;		//offset 0x0C	port pullup/pulldown register
	volatile uint32_t IDR;			// offset 0x10  port input data register
	volatile uint32_t ODR;			// offset 0x14  port output data register
	volatile uint32_t BSRR;			// offset 0x18 port bit set/reset register
	volatile uint32_t LCKR;			// offset 0x1C port configuration lock register
	volatile uint32_t AFR[2];		// offset 0x20-0x24	alternate function registers: low = [0] high = [1]
}GPIO_RegDef_t ;

typedef struct
{
	volatile uint32_t SR;			// offset 0x00 		status register
	volatile uint32_t DR;			// offset 0x04 		data register
	volatile uint32_t BRR;			// offset 0x08 		baud rate register
	volatile uint32_t CR1;			// offset 0x0C		control register 1
	volatile uint32_t CR2;			// offset 0x10 		control register 2
	volatile uint32_t CR3;			// offset 0x14		control register 3
	volatile uint32_t GTPR;			// offset 0x18		guard time and prescaler register
}USART_RegDef_t;


typedef struct
{
  volatile uint32_t CR;
  volatile uint32_t PLLCFGR;
  volatile uint32_t CFGR;
  volatile uint32_t CIR;
  volatile uint32_t AHB1RSTR;
  volatile uint32_t AHB2RSTR;
  volatile uint32_t AHB3RSTR;
  uint32_t      RESERVED0;
  volatile uint32_t APB1RSTR;
  volatile uint32_t APB2RSTR;
  uint32_t      RESERVED1[2];
  volatile uint32_t AHB1ENR;
  volatile uint32_t AHB2ENR;
  volatile uint32_t AHB3ENR;
  uint32_t      RESERVED2;
  volatile uint32_t APB1ENR;
  volatile uint32_t APB2ENR;
  uint32_t      RESERVED3[2];
  volatile uint32_t AHB1LPENR;
  volatile uint32_t AHB2LPENR;
  volatile uint32_t AHB3LPENR;
  uint32_t      RESERVED4;
  volatile uint32_t APB1LPENR;
  volatile uint32_t APB2LPENR;
  uint32_t      RESERVED5[2];
  volatile uint32_t BDCR;
  volatile uint32_t CSR;
  uint32_t      RESERVED6[2];
  volatile uint32_t SSCGR;
  volatile uint32_t PLLI2SCFGR;
  volatile uint32_t PLLSAICFGR;
  volatile uint32_t DCKCFGR;
  volatile uint32_t CKGATENR;
  volatile uint32_t DCKCFGR2;
} RCC_RegDef_t;

typedef struct
{
	volatile uint32_t SR;  //status register offset: 0x00
	volatile uint32_t CR1;	// control register 1 offset: 0x04
	volatile uint32_t CR2;	// control register 2 offset: 0x08
	volatile uint32_t SMPR1;	// sample time register 1 offset: 0x0C
	volatile uint32_t SMPR2;	// sample time register 2 offset: 0x10
	volatile uint32_t JOFR[4];	// injected channel data offset register offset: 0x14-0x20
	volatile uint32_t HTR;		// watchdog higher threshold register offset: 0x24
	volatile uint32_t LTR;		// watchdog lower threshold register offset : 0x28
	volatile uint32_t SQR1;		// regular sequence register 1 		offset: 0x2C
	volatile uint32_t SQR2;		// regular sequence register 2 		offset: 0x30
	volatile uint32_t SQR3;		// regular sequence register 3 		offset: 0x34
	volatile uint32_t JSQR;		// injected sequence register 		offset: 0x38
	volatile uint32_t JDR[4];	// injected data register 			offset: 0x3C-0x48
	volatile uint32_t DR;		// regular data register 			offset: 0x4C
}ADC_RegDef_t;

typedef struct
{
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t OAR1;
	volatile uint32_t OAR2;
	volatile uint32_t DR;
	volatile uint32_t SR1;
	volatile uint32_t SR2;
	volatile uint32_t CCR;
	volatile uint32_t TRISE;
	volatile uint32_t FLTR;
}I2C_RegDef_t;

// #### Peripheral Definitions ####
#define GPIOA		((GPIO_RegDef_t *)GPIOA_BASE)
#define GPIOB		((GPIO_RegDef_t *)GPIOB_BASE)
#define GPIOC		((GPIO_RegDef_t *)GPIOC_BASE)
#define GPIOD		((GPIO_RegDef_t *)GPIOD_BASE)
#define GPIOE		((GPIO_RegDef_t *)GPIOE_BASE)
#define GPIOF		((GPIO_RegDef_t *)GPIOF_BASE)
#define GPIOG		((GPIO_RegDef_t *)GPIOG_BASE)
#define GPIOH		((GPIO_RegDef_t *)GPIOH_BASE)
#define GPIOI		((GPIO_RegDef_t *)GPIOI_BASE)
#define GPIOJ		((GPIO_RegDef_t *)GPIOJ_BASE)
#define GPIOK		((GPIO_RegDef_t *)GPIOK_BASE)

#define RCC         ((RCC_RegDef_t *)RCC_BASE)

#define USART2 		((USART_RegDef_t *)USART2_BASE)

#define ADC1 		((ADC_RegDef_t *)ADC1_BASE)
#define ADC2 		((ADC_RegDef_t *)ADC2_BASE)
#define ADC3 		((ADC_RegDef_t *)ADC3_BASE)

#define I2C1        ((I2C_RegDef_t *)I2C1_BASE)
#define I2C2        ((I2C_RegDef_t *)I2C2_BASE)
#define I2C3        ((I2C_RegDef_t *)I2C3_BASE)


// Clock enable macros for GPIO peripherals
#define GPIOA_PCLK_EN()			(RCC->AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN()			(RCC->AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_EN()			(RCC->AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_EN()			(RCC->AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_EN()			(RCC->AHB1ENR |= (1 << 4))
#define GPIOF_PCLK_EN()			(RCC->AHB1ENR |= (1 << 5))
#define GPIOG_PCLK_EN()			(RCC->AHB1ENR |= (1 << 6))
#define GPIOH_PCLK_EN()			(RCC->AHB1ENR |= (1 << 7))
#define GPIOI_PCLK_EN()			(RCC->AHB1ENR |= (1 << 8))

// Clock disable macros for GPIO peripherals
#define GPIOA_PCLK_DI()			(RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI()			(RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI()			(RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI()			(RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI()			(RCC->AHB1ENR &= ~(1 << 4))
#define GPIOF_PCLK_DI()			(RCC->AHB1ENR &= ~(1 << 5))
#define GPIOG_PCLK_DI()			(RCC->AHB1ENR &= ~(1 << 6))
#define GPIOH_PCLK_DI()			(RCC->AHB1ENR &= ~(1 << 7))
#define GPIOI_PCLK_DI()			(RCC->AHB1ENR &= ~(1 << 8))

// Clock enable macros for ADC peripherals
#define ADC1_PCLK_EN() 			(RCC->APB2ENR |= (1 << 8))
#define ADC2_PCLK_EN() 			(RCC->APB2ENR |= (1 << 9))
#define ADC3_PCLK_EN() 			(RCC->APB2ENR |= (1 << 10))

// Clock disable macros for ADC peripherals
#define ADC1_PCLK_DI() 			(RCC->APB2ENR &= ~(1 << 8))
#define ADC2_PCLK_DI() 			(RCC->APB2ENR &= ~(1 << 9))
#define ADC3_PCLK_DI() 			(RCC->APB2ENR &= ~(1 << 10))

/*
 * bit position definitions of I2C peripheral
 */
/*
 * Bit position definitions I2C_CR1
 */
#define I2C_CR1_PE						0
#define I2C_CR1_NOSTRETCH  				7
#define I2C_CR1_START 					8
#define I2C_CR1_STOP  				 	9
#define I2C_CR1_ACK 				 	10
#define I2C_CR1_SWRST  				 	15

/*
 * Bit position definitions I2C_CR2
 */
#define I2C_CR2_FREQ				 	0
#define I2C_CR2_ITERREN				 	8
#define I2C_CR2_ITEVTEN				 	9
#define I2C_CR2_ITBUFEN 			    10

/*
 * Bit position definitions I2C_OAR1
 */
#define I2C_OAR1_ADD0    				 0
#define I2C_OAR1_ADD71 				 	 1
#define I2C_OAR1_ADD98  			 	 8
#define I2C_OAR1_ADDMODE   			 	15

/*
 * Bit position definitions I2C_SR1
 */

#define I2C_SR1_SB 					 	0
#define I2C_SR1_ADDR 				 	1
#define I2C_SR1_BTF 					2
#define I2C_SR1_ADD10 					3
#define I2C_SR1_STOPF 					4
#define I2C_SR1_RXNE 					6
#define I2C_SR1_TXE 					7
#define I2C_SR1_BERR 					8
#define I2C_SR1_ARLO 					9
#define I2C_SR1_AF 					 	10
#define I2C_SR1_OVR 					11
#define I2C_SR1_TIMEOUT 				14

/*
 * Bit position definitions I2C_SR2
 */
#define I2C_SR2_MSL						0
#define I2C_SR2_BUSY 					1
#define I2C_SR2_TRA 					2
#define I2C_SR2_GENCALL 				4
#define I2C_SR2_DUALF 					7

/*
 * Bit position definitions I2C_CCR
 */
#define I2C_CCR_CCR 					 0
#define I2C_CCR_DUTY 					14
#define I2C_CCR_FS  				 	15


// Clock enable macros for I2C peripherals
#define I2C1_PCLK_EN()			(RCC->APB1ENR |= (1 << 21))
#define I2C2_PCLK_EN()			(RCC->APB1ENR |= (1 << 22))
#define I2C3_PCLK_EN()			(RCC->APB1ENR |= (1 << 23))

// Clock disable macros for I2C peripherals
#define I2C1_PCLK_DI()			(RCC->APB1ENR &= ~(1 << 21))
#define I2C2_PCLK_DI()			(RCC->APB1ENR &= ~(1 << 22))
#define I2C3_PCLK_DI()			(RCC->APB1ENR &= ~(1 << 23))

// Clock enable macros for USART peripherals
#define USART2_PCLK_EN()			(RCC->APB1ENR |= (1 << 17))

// Clock disable macros for USART peripherals
#define USART2_PCLK_DI()			(RCC->APB1ENR &= ~(1 << 17))

// state macros
#define ENABLE	1
#define DISABLE 0
#define SET 				ENABLE
#define RESET 				DISABLE
#define GPIO_PIN_SET        SET
#define GPIO_PIN_RESET      RESET
#define FLAG_RESET         RESET
#define FLAG_SET 			SET


#include "stm32f407xx_gpio_driver.h"
#include "stm32f407xx_usart_driver.h"
#include "stm32f407xx_adc_driver.h"
#include "stm32f407xx_i2c_driver.h"

#endif /* STM32F407XX_H_ */
