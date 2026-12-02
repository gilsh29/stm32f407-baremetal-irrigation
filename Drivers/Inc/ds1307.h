/*
 * ds1307.h
 *
 *  Created on: 25 Nov 2026
 *      Author: gilsh
 */

#ifndef INC_DS1307_H_
#define INC_DS1307_H_

#include <stdint.h>
#include <stm32f407xx_i2c_driver.h>

// DS1307 7-bit I2C slave address
#define DS1307_I2C_ADDRESS 		0X68U

// register addresses
#define DS1307_ADDR_SEC		0x00U
#define DS1307_ADDR_MIN		0x01U
#define DS1307_ADDR_HRS		0x02U
#define DS1307_ADDR_DAY		0x03U
#define DS1307_ADDR_DATE	0x04U
#define DS1307_ADDR_MONTH	0x05U
#define DS1307_ADDR_YEAR	0x06U
#define DS1307_ADDR_CONTROL	0x07U

// time format options
#define TIME_FORMAT_12HRS_AM	0U
#define TIME_FORMAT_12HRS_PM	1U
#define TIME_FORMAT_24HRS		2U

/* Days of the week (DS1307 uses 1-7) */
#define SUNDAY                  1U
#define MONDAY                  2U
#define TUESDAY                 3U
#define WEDNESDAY               4U
#define THURSDAY                5U
#define FRIDAY                  6U
#define SATURDAY                7U

typedef struct
{
	uint8_t seconds;
	uint8_t minutes;
	uint8_t hours;
	uint8_t time_format;
}RTC_Time_t;

typedef struct
{
	uint8_t day;
	uint8_t date;
	uint8_t month;
	uint8_t year;
}RTC_Date_t;

// Public APIs
uint8_t ds1307_init(I2C_Handle_t *pI2CHandle);
void ds1307_set_current_time(RTC_Time_t *rtc_time);
void ds1307_get_current_time(RTC_Time_t *rtc_time);
void ds1307_set_current_date(RTC_Date_t *rtc_date);
void ds1307_get_current_date(RTC_Date_t *rtc_date);

#endif /* INC_DS1307_H_ */
