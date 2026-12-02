/*
 * pump.c
 *
 *  Created on: 29 Nov 2026
 *      Author: gilsh
 */

#include "pump.h"
static uint8_t current_pump_state = PUMP_STATE_OFF;

void pump_init(void)
{
    GPIO_PeriClockControl(PUMP_GPIO_PORT, ENABLE);

    GPIO_Handle_t pump_pin;
    pump_pin.pGPIOx = PUMP_GPIO_PORT;
    pump_pin.GPIO_PinConfig.GPIO_PinNumber      = PUMP_GPIO_PIN;
    pump_pin.GPIO_PinConfig.GPIO_PinMode        = GPIO_OUTPUT_MODE;
    pump_pin.GPIO_PinConfig.GPIO_OPType         = GPIO_OTYPE_PP;
    pump_pin.GPIO_PinConfig.GPIO_PinSpeed       = GPIO_SPEED_LOW;
    pump_pin.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NOPUPD;

    GPIO_Init(&pump_pin);
    pump_off(); // Guarantee safe OFF state on startup
}

void pump_on(void)
{
    GPIO_WriteToOutputPin(PUMP_GPIO_PORT, PUMP_GPIO_PIN, PUMP_PIN_ON);
    current_pump_state = PUMP_STATE_ON;
}

void pump_off(void)
{
    GPIO_WriteToOutputPin(PUMP_GPIO_PORT, PUMP_GPIO_PIN, PUMP_PIN_OFF);
    current_pump_state = PUMP_STATE_OFF;
}

uint8_t pump_get_state(void)
{
    return current_pump_state;
}
