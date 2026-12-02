#ifndef LCD_I2C_H_
#define LCD_I2C_H_

#include <stdint.h>
#include "stm32f407xx_i2c_driver.h"

#define LCD_BACKLIGHT    0x08
#define LCD_EN           0x04
#define LCD_RS_DATA      0x01
#define LCD_RS_CMD       0x00

void lcd_init(I2C_Handle_t *pI2CHandle, uint8_t i2c_addr);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_print_string(const char *str);

#endif /* LCD_I2C_H_ */
