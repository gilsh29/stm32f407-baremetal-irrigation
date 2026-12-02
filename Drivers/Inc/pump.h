/*
 * pump.h
 *
 *  Created on: 29 Nov 2026
 *      Author: gilsh
 */

#ifndef INC_PUMP_H_
#define INC_PUMP_H_

#include <stdint.h>
#include "stm32f407xx_gpio_driver.h"

#define PUMP_GPIO_PORT	GPIOD
#define PUMP_GPIO_PIN	GPIO_PIN_NO_12

// active low relay logic
#define PUMP_STATE_ON	1
#define PUMP_STATE_OFF	0
#define PUMP_PIN_ON		0
#define PUMP_PIN_OFF	1

void pump_init(void);
void pump_on(void);
void pump_off(void);
uint8_t pump_get_state(void);

#endif /* INC_PUMP_H_ */
