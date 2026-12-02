#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stm32f407xx.h>
#include <stm32f407xx_usart_driver.h>
#include <stm32f407xx_gpio_driver.h>
#include <stm32f407xx_adc_driver.h>
#include <ds1307.h>
#include "lcd_i2c.h"

/* ---------------- Calibration & Hardware Polarity ---------------- */
#define ADC_DRY_VAL          2285
#define ADC_WET_VAL          660
#define ADC_SAMPLES          8

// Active-LOW relay (flip to 1 / 0 if Active-HIGH)
#define PUMP_PIN_ON          1
#define PUMP_PIN_OFF         0

// Keep 0 now that the DS1307 is synced to real time
#define SET_RTC_TIME         0

/* ---------------- Irrigation Control Parameters ------------------ */
#define WATER_START_HOUR     6      // Allowed watering window: 06:00 to 20:59
#define WATER_END_HOUR       21
#define MOISTURE_LOW_PCT     40     // Start watering below 40%
#define MOISTURE_HIGH_PCT    65     // Stop watering at or above 65%
#define MAX_WATER_SEC        10     // Safety cutoff: max continuous run time
#define COOLDOWN_SEC         5     // Soak wait (set to 300-600 for real soil)

#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif

typedef enum {
    STATE_IDLE = 0,
    STATE_WATERING,
    STATE_COOLDOWN
} IrrigationState_t;

static USART_Handle_t USART2_Handle;
static I2C_Handle_t   RTC_I2C1_Handle;

/* ---------------- Timing & Pump Helpers -------------------------- */
static void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
    {
        for (volatile uint32_t j = 0; j < 1600; j++);
    }
}

static void pump_on(void)
{
    GPIO_WriteToOutputPin(GPIOD, GPIO_PIN_NO_12, PUMP_PIN_ON);
}

static void pump_off(void)
{
    GPIO_WriteToOutputPin(GPIOD, GPIO_PIN_NO_12, PUMP_PIN_OFF);
}

/* ---------------- I2C LCD Auto-Detection ------------------------- */
static uint8_t i2c_probe_addr(I2C_Handle_t *pI2CHandle, uint8_t addr)
{
    uint32_t timeout = 50000;

    while ((pI2CHandle->pI2Cx->SR2 & (1U << 1)) && timeout--);
    if (timeout == 0) return 0;

    pI2CHandle->pI2Cx->SR1 &= ~(1U << 10);
    pI2CHandle->pI2Cx->CR1 |=  (1U << 8);

    timeout = 50000;
    while (!(pI2CHandle->pI2Cx->SR1 & (1U << 0)) && timeout--);
    if (timeout == 0) return 0;

    pI2CHandle->pI2Cx->DR = (uint32_t)(addr << 1);

    timeout = 50000;
    while (timeout--)
    {
        uint32_t sr1 = pI2CHandle->pI2Cx->SR1;
        if (sr1 & (1U << 1))
        {
            volatile uint32_t dummy = pI2CHandle->pI2Cx->SR1;
            dummy = pI2CHandle->pI2Cx->SR2;
            (void)dummy;
            pI2CHandle->pI2Cx->CR1 |= (1U << 9);
            delay_ms(2);
            return 1;
        }
        if (sr1 & (1U << 10))
        {
            pI2CHandle->pI2Cx->SR1 &= ~(1U << 10);
            pI2CHandle->pI2Cx->CR1 |=  (1U << 9);
            delay_ms(2);
            return 0;
        }
    }

    pI2CHandle->pI2Cx->CR1 |= (1U << 9);
    delay_ms(2);
    return 0;
}

static uint8_t i2c_find_lcd_addr(I2C_Handle_t *pI2CHandle)
{
    for (uint8_t addr = 0x20; addr <= 0x27; addr++)
    {
        if (i2c_probe_addr(pI2CHandle, addr)) return addr;
    }
    for (uint8_t addr = 0x38; addr <= 0x3F; addr++)
    {
        if (i2c_probe_addr(pI2CHandle, addr)) return addr;
    }
    return 0;
}

/* ---------------- Peripheral Initialization ---------------------- */
static void uart2_init(void)
{
    GPIO_PeriClockControl(GPIOD, ENABLE);
    USART_PeriClockControl(USART2, ENABLE);

    GPIO_Handle_t usart_pins;
    memset(&usart_pins, 0, sizeof(usart_pins));
    usart_pins.pGPIOx = GPIOD;
    usart_pins.GPIO_PinConfig.GPIO_PinMode        = GPIO_ALTFUN_MODE;
    usart_pins.GPIO_PinConfig.GPIO_OPType         = GPIO_OTYPE_PP;
    usart_pins.GPIO_PinConfig.GPIO_PinSpeed       = GPIO_SPEED_MID;
    usart_pins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PU;
    usart_pins.GPIO_PinConfig.GPIO_PinAltFunMode  = GPIO_AF_MODE_7;

    usart_pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
    GPIO_Init(&usart_pins);
    usart_pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
    GPIO_Init(&usart_pins);

    memset(&USART2_Handle, 0, sizeof(USART2_Handle));
    USART2_Handle.pUSART = USART2;
    USART2_Handle.USART_PinConfig.USART_Mode          = USART_MODE_ONLY_TX;
    USART2_Handle.USART_PinConfig.USART_Baud          = 115200;
    USART2_Handle.USART_PinConfig.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
    USART2_Handle.USART_PinConfig.USART_NoOfStopBits  = USART_STOPBITS_1;
    USART2_Handle.USART_PinConfig.USART_ParityControl = USART_PARITY_DISABLE;
    USART2_Handle.USART_PinConfig.USART_WordLength    = USART_WORDLEN_8BITS;
    USART_Init(&USART2_Handle);
}

static void i2c1_init(void)
{
    GPIO_PeriClockControl(GPIOB, ENABLE);
    I2C_PeriClockControl(I2C1, ENABLE);

    GPIO_Handle_t i2c_pins;
    memset(&i2c_pins, 0, sizeof(i2c_pins));
    i2c_pins.pGPIOx = GPIOB;
    i2c_pins.GPIO_PinConfig.GPIO_PinMode        = GPIO_ALTFUN_MODE;
    i2c_pins.GPIO_PinConfig.GPIO_PinSpeed       = GPIO_SPEED_LOW;
    i2c_pins.GPIO_PinConfig.GPIO_OPType         = GPIO_OTYPE_OD;
    i2c_pins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NOPUPD;
    i2c_pins.GPIO_PinConfig.GPIO_PinAltFunMode  = GPIO_AF_MODE_4;

    i2c_pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
    GPIO_Init(&i2c_pins);
    i2c_pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_7;
    GPIO_Init(&i2c_pins);

    I2C_PEControl(I2C1, DISABLE);

    memset(&RTC_I2C1_Handle, 0, sizeof(RTC_I2C1_Handle));
    RTC_I2C1_Handle.pI2Cx = I2C1;
    RTC_I2C1_Handle.I2C_Config.I2C_AckControl    = I2C_ACK_EN;
    RTC_I2C1_Handle.I2C_Config.I2C_DeviceAddress = 0x67;
    RTC_I2C1_Handle.I2C_Config.I2C_FMDutyCycle   = I2C_FM_DUTY_2;
    RTC_I2C1_Handle.I2C_Config.I2C_SCLSpeed      = I2C_SCL_SPEED_SM;

    I2C_Init(&RTC_I2C1_Handle);
    I2C_PEControl(I2C1, ENABLE);
    I2C_ACKControl(I2C1, I2C_ACK_EN);
}

static void moisture_sensor_init(void)
{
    GPIO_PeriClockControl(GPIOC, ENABLE);
    ADC_PeriClockControl(ADC1, ENABLE);

    GPIO_Handle_t sensor_pin;
    memset(&sensor_pin, 0, sizeof(sensor_pin));
    sensor_pin.pGPIOx = GPIOC;
    sensor_pin.GPIO_PinConfig.GPIO_PinNumber      = GPIO_PIN_NO_1;
    sensor_pin.GPIO_PinConfig.GPIO_PinMode        = GPIO_ANALOG_MODE;
    sensor_pin.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NOPUPD;
    GPIO_Init(&sensor_pin);

    ADC_ConversionControl(ADC1, ENABLE);

    ADC_Handle_t adc1_sensor;
    memset(&adc1_sensor, 0, sizeof(adc1_sensor));
    adc1_sensor.pADCx = ADC1;
    adc1_sensor.ADC_Config.ADC_ChannelNumber  = ADC_CH_11;
    adc1_sensor.ADC_Config.ADC_ConversionType = ADC_CONT_CONV;
    adc1_sensor.ADC_Config.ADC_DataAlignment  = ADC_RIGHT_ALIGN;
    adc1_sensor.ADC_Config.ADC_Resolution     = ADC_RES_12BIT;
    adc1_sensor.ADC_Config.ADC_SampleTime     = ADC_SMPTIME_480CYC;
    adc1_sensor.ADC_Config.ADC_SequenceLength = ADC_CHSEQ_LEN1;
    ADC_Init(&adc1_sensor);
}

static void pump_gpio_init(void)
{
    GPIO_PeriClockControl(GPIOD, ENABLE);

    GPIO_Handle_t pump_pin;
    memset(&pump_pin, 0, sizeof(pump_pin));
    pump_pin.pGPIOx = GPIOD;
    pump_pin.GPIO_PinConfig.GPIO_PinNumber      = GPIO_PIN_NO_12;
    pump_pin.GPIO_PinConfig.GPIO_PinMode        = GPIO_OUTPUT_MODE;
    pump_pin.GPIO_PinConfig.GPIO_OPType         = GPIO_OTYPE_PP;
    pump_pin.GPIO_PinConfig.GPIO_PinSpeed       = GPIO_SPEED_LOW;
    pump_pin.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NOPUPD;

    // Pre-load OFF before switching to output mode to prevent boot glitch
    pump_off();
    GPIO_Init(&pump_pin);
}

/* ---------------- Sensor & Control Logic ------------------------- */
static uint16_t read_moisture_raw_avg(void)
{
    uint32_t sum = 0;
    for (uint8_t i = 0; i < ADC_SAMPLES; i++)
    {
        sum += ADC_ReadData(ADC1);
    }
    return (uint16_t)(sum / ADC_SAMPLES);
}

static uint8_t raw_to_moisture_percent(uint16_t raw)
{
    int32_t clamped = (int32_t)raw;
    if (clamped > ADC_DRY_VAL) clamped = ADC_DRY_VAL;
    if (clamped < ADC_WET_VAL) clamped = ADC_WET_VAL;

    return (uint8_t)((ADC_DRY_VAL - clamped) * 100 / (ADC_DRY_VAL - ADC_WET_VAL));
}

static uint8_t is_within_watering_window(uint8_t hour)
{
    return (hour >= WATER_START_HOUR && hour < WATER_END_HOUR);
}

static void irrigation_update_1s(IrrigationState_t *state,
                                 uint16_t *state_timer_sec,
                                 uint8_t hour,
                                 uint8_t moisture_pct)
{
    uint8_t in_window = is_within_watering_window(hour);

    switch (*state)
    {
        case STATE_IDLE:
            pump_off();
            if (in_window && moisture_pct < MOISTURE_LOW_PCT)
            {
                pump_on();
                *state_timer_sec = 0;
                *state = STATE_WATERING;
            }
            break;

        case STATE_WATERING:
            (*state_timer_sec)++;
            if (!in_window ||
                moisture_pct >= MOISTURE_HIGH_PCT ||
                *state_timer_sec >= MAX_WATER_SEC)
            {
                pump_off();
                *state_timer_sec = 0;
                *state = STATE_COOLDOWN;
            }
            break;

        case STATE_COOLDOWN:
            pump_off();
            (*state_timer_sec)++;
            if (*state_timer_sec >= COOLDOWN_SEC)
            {
                *state_timer_sec = 0;
                *state = STATE_IDLE;
            }
            break;

        default:
            pump_off();
            *state_timer_sec = 0;
            *state = STATE_IDLE;
            break;
    }
}

#if SET_RTC_TIME
static void set_rtc_from_compile_time(void)
{
    const char *t = __TIME__;
    uint8_t hrs  = (uint8_t)((t[0] - '0') * 10 + (t[1] - '0'));
    uint8_t mins = (uint8_t)((t[3] - '0') * 10 + (t[4] - '0'));
    uint8_t secs = (uint8_t)((t[6] - '0') * 10 + (t[7] - '0'));

    secs += 8;
    if (secs >= 60) { secs -= 60; mins++; }
    if (mins >= 60) { mins -= 60; hrs++;  }
    if (hrs  >= 24) { hrs  -= 24;         }

    RTC_Time_t compile_time;
    compile_time.hours       = hrs;
    compile_time.minutes     = mins;
    compile_time.seconds     = secs;
    compile_time.time_format = TIME_FORMAT_24HRS;
    ds1307_set_current_time(&compile_time);
}
#endif

static void i2c1_recover(void)
{
    I2C1->CR1 |= (1U << 15);   // Assert I2C1 software reset (SWRST)
    delay_ms(2);
    I2C1->CR1 &= ~(1U << 15);  // Release SWRST
    i2c1_init();               // Restore clock, speed, PE, and ACK
}

/* ---------------- Main Application ------------------------------- */
int main(void)
{
    uart2_init();
    i2c1_init();
    moisture_sensor_init();
    pump_gpio_init();

    ds1307_init(&RTC_I2C1_Handle);
#if SET_RTC_TIME
    set_rtc_from_compile_time();
#endif

    uint8_t lcd_addr = i2c_find_lcd_addr(&RTC_I2C1_Handle);
    I2C_ACKControl(I2C1, I2C_ACK_EN);

    if (lcd_addr != 0)
    {
        lcd_init(&RTC_I2C1_Handle, lcd_addr);
        lcd_set_cursor(0, 0);
        lcd_print_string("Time:");
    }

    RTC_Time_t current_time;
    IrrigationState_t irr_state = STATE_IDLE;
    uint16_t state_timer_sec = 0;
    uint8_t last_second = 0xFF;

    char lcd_row0[17];
    char lcd_row1[17];
    char uart_msg[96];

    uint8_t  force_lcd_refresh = 1;
        uint32_t watering_ms       = 0;

        while (1)
        {
            /* --- SILENT-I2C MODE: While pump runs, NEVER touch I2C1 --- */
            if (irr_state == STATE_WATERING)
            {
                uint16_t raw_adc     = read_moisture_raw_avg();
                uint8_t moisture_pct = raw_to_moisture_percent(raw_adc);

                // Print live ADC telemetry every 500 ms over UART (cannot deadlock)
                if ((watering_ms % 500U) == 0U)
                {
                    snprintf(uart_msg, sizeof(uart_msg),
                             "[WATERING %lus] Raw:%4u | Moisture:%3u%%\r\n",
                             (unsigned long)(watering_ms / 1000U), raw_adc, moisture_pct);
                    USART_SendData(&USART2_Handle, (uint8_t *)uart_msg, strlen(uart_msg));
                }

                if (moisture_pct >= MOISTURE_HIGH_PCT ||
                    watering_ms  >= ((uint32_t)MAX_WATER_SEC * 1000U))
                {
                    pump_off();
                    delay_ms(150);        // Wait for motor spin-down EMI to stop
                    i2c1_recover();       // Clear any noise-latched I2C1 flags

                    watering_ms       = 0;
                    state_timer_sec   = 0;
                    irr_state         = STATE_COOLDOWN;
                    force_lcd_refresh = 1;
                }
                else
                {
                    delay_ms(50);
                    watering_ms += 50U;
                }
                continue;
            }

            /* --- NORMAL MODE (Pump is OFF): Safe to poll DS1307 and LCD --- */
            ds1307_get_current_time(&current_time);

            if (current_time.seconds != last_second || force_lcd_refresh)
            {
                uint8_t tick_1s   = (current_time.seconds != last_second);
                last_second       = current_time.seconds;
                force_lcd_refresh = 0;

                uint16_t raw_adc     = read_moisture_raw_avg();
                uint8_t moisture_pct = raw_to_moisture_percent(raw_adc);

                IrrigationState_t prev_state = irr_state;
                if (tick_1s)
                {
                    irrigation_update_1s(&irr_state,
                                         &state_timer_sec,
                                         current_time.hours,
                                         moisture_pct);
                }

                // Hold pump OFF until LCD finishes displaying PUMP:ON
                uint8_t start_watering = (prev_state != STATE_WATERING && irr_state == STATE_WATERING);
                if (start_watering)
                {
                    pump_off();
                }

                const char *pump_tag = "OFF";
                if (irr_state == STATE_WATERING)      pump_tag = "ON ";
                else if (irr_state == STATE_COOLDOWN) pump_tag = "CD ";

                snprintf(lcd_row0, sizeof(lcd_row0), "%02d:%02d:%02d",
                         current_time.hours,
                         current_time.minutes,
                         current_time.seconds);

                snprintf(lcd_row1, sizeof(lcd_row1), "M:%3u%%  PUMP:%-3s",
                         moisture_pct,
                         pump_tag);

                if (lcd_addr != 0)
                {
                    lcd_set_cursor(0, 6);
                    lcd_print_string(lcd_row0);

                    lcd_set_cursor(1, 0);
                    lcd_print_string(lcd_row1);
                }

                snprintf(uart_msg, sizeof(uart_msg),
                         "[%s] Raw:%4u | Moisture:%3u%% | State:%s (%us)\r\n",
                         lcd_row0, raw_adc, moisture_pct, pump_tag, state_timer_sec);
                USART_SendData(&USART2_Handle, (uint8_t *)uart_msg, strlen(uart_msg));

                // I2C1 is now completely idle: turn pump ON and enter Silent-I2C loop
                if (start_watering)
                {
                    watering_ms = 0;
                    pump_on();
                    delay_ms(50);
                }
            }

            delay_ms(100);
        }
}
