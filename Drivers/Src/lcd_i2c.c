#include "lcd_i2c.h"

static I2C_Handle_t *g_lcd_i2c = 0;
static uint8_t g_lcd_addr = 0x27;

static void lcd_delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
    {
        for (volatile uint32_t j = 0; j < 4000; j++);
    }
}

static void lcd_i2c_write(uint8_t *buf, uint8_t len)
{
    I2C_MasterSendData(g_lcd_i2c, buf, len, g_lcd_addr);
}

static void lcd_write_4bits(uint8_t nibble)
{
    uint8_t data = (nibble & 0xF0) | LCD_BACKLIGHT;
    uint8_t buf[3] = {
        data,
        (uint8_t)(data | LCD_EN),
        data
    };
    lcd_i2c_write(buf, 3);
}

static void lcd_send_byte(uint8_t val, uint8_t mode)
{
    uint8_t high_data = (val & 0xF0) | mode | LCD_BACKLIGHT;
    uint8_t low_data  = ((val << 4) & 0xF0) | mode | LCD_BACKLIGHT;

    uint8_t buf[6] = {
        high_data, (uint8_t)(high_data | LCD_EN), high_data,
        low_data,  (uint8_t)(low_data  | LCD_EN), low_data
    };
    lcd_i2c_write(buf, 6);
}

static void lcd_send_cmd(uint8_t cmd)
{
    lcd_send_byte(cmd, LCD_RS_CMD);
    lcd_delay_ms(2);
}

static void lcd_send_data(uint8_t data)
{
    lcd_send_byte(data, LCD_RS_DATA);
}

void lcd_init(I2C_Handle_t *pI2CHandle, uint8_t i2c_addr)
{
    g_lcd_i2c  = pI2CHandle;
    g_lcd_addr = i2c_addr;

    // HD44780 4-bit initialization sequence
    lcd_delay_ms(50);
    lcd_write_4bits(0x30);
    lcd_delay_ms(10);
    lcd_write_4bits(0x30);
    lcd_delay_ms(5);
    lcd_write_4bits(0x30);
    lcd_delay_ms(2);
    lcd_write_4bits(0x20); // Switch to 4-bit mode
    lcd_delay_ms(2);

    lcd_send_cmd(0x28);    // 4-bit, 2 lines, 5x8 font
    lcd_send_cmd(0x08);    // Display OFF
    lcd_clear();           // Clear display
    lcd_send_cmd(0x06);    // Entry mode: increment right
    lcd_send_cmd(0x0C);    // Display ON, cursor OFF, blink OFF
}

void lcd_clear(void)
{
    lcd_send_cmd(0x01);
    lcd_delay_ms(5);
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

void lcd_print_string(const char *str)
{
    while (*str)
    {
        lcd_send_data((uint8_t)(*str++));
    }
}
