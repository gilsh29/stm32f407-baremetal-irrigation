/*
 * ds1307.c
 *
 *  Created on: 25 Nov 2026
 *      Author: gilsh
 */


#include "ds1307.h"
#include <stdio.h>

// pointer to the initialized I2C handle
static I2C_Handle_t *g_ds1307_i2c = NULL;

// private helper prototypes
static void ds1307_write(uint8_t value, uint8_t reg_addr);
static uint8_t ds1307_read(uint8_t reg_addr);
static uint8_t binary_to_bcd(uint8_t value);
static uint8_t bcd_to_binary(uint8_t value);

//write 1 byte to DS1307 register
static void ds1307_write(uint8_t value, uint8_t reg_addr)
{
	uint8_t tx[2];
	tx[0] = reg_addr;
	tx[1] = value;

	I2C_MasterSendData(g_ds1307_i2c, tx, 2, DS1307_I2C_ADDRESS);
}

static uint8_t ds1307_read(uint8_t reg_addr)
{
    uint8_t data = 0;

    // 1. Write register address to move the DS1307's internal pointer
    I2C_MasterSendData(g_ds1307_i2c, &reg_addr, 1, DS1307_I2C_ADDRESS);

    // 2. Read 1 byte from that register
    I2C_MasterReceiveData(g_ds1307_i2c, &data, 1, DS1307_I2C_ADDRESS);

    return data;
}

// convert standard binary to BCD
static uint8_t binary_to_bcd(uint8_t value)
{
	uint8_t tens = value / 10U;
	uint8_t ones = value % 10U;

	return (uint8_t)((tens << 4) | ones);
}

// convert BCD to standard binary
static uint8_t bcd_to_binary(uint8_t value)
{
	uint8_t tens = (value >> 4) * 10U;
	uint8_t ones = value & 0x0FU;

	return (uint8_t)(tens + ones);
}

uint8_t ds1307_init(I2C_Handle_t *pI2CHandle)
{
	// save the initialized i2c handle for ds1307 read/write
	g_ds1307_i2c = pI2CHandle;

	// Read the current seconds register without overwriting it
	uint8_t seconds = ds1307_read(DS1307_ADDR_SEC);

	 // read back seconds register and return bit 7 (0 = clock running, 1 = halted)
	// for error handling
	uint8_t clock_state = ds1307_read(DS1307_ADDR_SEC);
	return (clock_state >> 7) & 0x1;
}

void ds1307_set_current_time(RTC_Time_t *rtc_time)
{
	uint8_t seconds, hrs;

	// convert seconds to bcd and ensure bit 7 remains 0
	seconds = binary_to_bcd(rtc_time->seconds);
	seconds &= ~(1 << 7);
	ds1307_write(seconds, DS1307_ADDR_SEC);

	// minutes
	ds1307_write(binary_to_bcd(rtc_time->minutes), DS1307_ADDR_MIN);

	// hours
	hrs = binary_to_bcd(rtc_time->hours);
	if(rtc_time->time_format == TIME_FORMAT_24HRS)
	{
		hrs &= ~(1 << 6); // 24 hour mode
	}
	else
	{
		hrs |= (1 << 6); // 12 hour mode
		if(rtc_time->time_format == TIME_FORMAT_12HRS_PM)
			hrs |= (1 << 5); // PM
		else
			hrs &= ~(1 << 5); // AM
	}

	ds1307_write(hrs, DS1307_ADDR_HRS);
}

void ds1307_get_current_time(RTC_Time_t *rtc_time)
{
	uint8_t seconds, hrs;

	// mask out bit 7 (ch) before converting seconds
	seconds = ds1307_read(DS1307_ADDR_SEC);
	seconds &= ~(1 << 7);
	rtc_time->seconds = bcd_to_binary(seconds);

	// Minutes
	 rtc_time->minutes = bcd_to_binary(ds1307_read(DS1307_ADDR_MIN));

	 // Hours
	 // check bit 6 to see if 12hr or 24hr mode is activated
	 hrs = ds1307_read(DS1307_ADDR_HRS);
	 if(hrs & (1 << 6))
	 {
		 // 12 hour mode
		 rtc_time->time_format = (hrs & (1 << 5)) ? TIME_FORMAT_12HRS_PM: TIME_FORMAT_12HRS_PM;
		 hrs &= ~(0x3 << 5); // clear bits 5 and 6 before bcd conversion
	 }
	 else
	 {
		 // 24 hour mode
		 rtc_time->time_format = TIME_FORMAT_24HRS;
		 hrs &= ~(1 << 6); // ensure bit 6 is clear
	 }
	 rtc_time->hours = bcd_to_binary(hrs);
}
