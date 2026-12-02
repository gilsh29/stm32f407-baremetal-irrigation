

https://github.com/user-attachments/assets/80d54270-0733-494a-99a7-1602e735ca34



# Bare-Metal STM32F407 Automated Irrigation System

A register-level, bare-metal C automated plant irrigation controller built on the **STM32F407G-DISC1** development board—written from scratch without HAL or CubeMX generated drivers. The system monitors soil moisture, tracks real-world time, displays live status on an I2C LCD, streams UART telemetry, and controls a 5V submersible water pump through a fail-safe Finite State Machine (FSM).

![Hardware Setup](media/Irrigation_System_Setup.jpeg)

## Demo Video




---

## Key Features
* **100% Bare-Metal Custom Drivers:** Hand-written register-level drivers for `GPIO`, `I2C1`, `USART2`, `ADC1`, `DS1307` RTC, and `HD44780` (PCF8574) I2C LCD.
* **Shared I2C Bus Architecture:** DS1307 Real-Time Clock and 16x2 LCD share `I2C1` with non-blocking runtime address probing (`0x20–0x27`, `0x38–0x3F`).
* **3-State Irrigation FSM:** Implements moisture hysteresis, a scheduled daytime watering window (`06:00–20:59`), a 10-second max run-time safety cutoff, and a soak cooldown period.
* **EMI-Resilient Pump Control:** Uses a Silent-I2C watering loop with post-shutoff `I2C1` `SWRST` peripheral recovery to prevent brushed DC motor noise from locking up the bus.
* **Live Telemetry:** Real-time status updates on a 16x2 LCD and structured debug logs over `USART2` (`115200` baud).

---

## Hardware Architecture & Pinout

| Peripheral / Component | STM32F407 Pin(s) | Interface / Mode | Notes |
| :--- | :--- | :--- | :--- |
| **DS1307 RTC Module** | `PB6` (SCL), `PB7` (SDA) | `I2C1` (AF4, Open-Drain) | Shared bus, 100 kHz Standard Mode |
| **16x2 LCD (PCF8574)** | `PB6` (SCL), `PB7` (SDA) | `I2C1` (AF4, Open-Drain) | Auto-detected address, 4-bit I2C mode |
| **Soil Moisture Sensor** | `PC1` | `ADC1_IN11` (Analog) | 12-bit, 480-cycle sample time, 8x average |
| **5V Relay + Water Pump** | `PD12` | GPIO Output (Push-Pull) | Active-HIGH trigger, isolated 5V pump supply |
| **UART Telemetry (PC)** | `PD5` (TX), `PD6` (RX) | `USART2` (AF7) | `115200` baud, 8N1 |

---

## Irrigation Control Logic (FSM)

The controller ticks every second using the DS1307 RTC and transitions across three states:

| State | Pump | Behavior & Exit Conditions |
| :--- | :--- | :--- |
| **`STATE_IDLE`** | `OFF` | Monitors moisture once per second during the allowed window (`06:00–20:59`). Transitions to `STATE_WATERING` when moisture drops below `30%`. |
| **`STATE_WATERING`** | `ON` | Polls `ADC1` every `50 ms` while pausing `I2C1`. Transitions to `STATE_COOLDOWN` when moisture reaches `60%` or the `10 s` safety timer expires. |
| **`STATE_COOLDOWN`** | `OFF` | Holds the pump off (`30 s` for bench testing; configurable to `300–600 s` for soil soak time) before returning to `STATE_IDLE`. |

**16x2 LCD Display Layout:**
```text
Row 0: Time: 13:25:04
Row 1: M: 45%  PUMP:OFF   (States: ON / OFF / CD)
```

---

## Engineering Challenges & Solutions

* **Brushed Motor EMI Locking Up `I2C1`:** Continuous electromagnetic noise from the spinning 5V DC pump occasionally corrupted `I2C1` frames and trapped polling flag waits with the pump latched ON. Solved in firmware by pausing all `I2C1` transactions during `STATE_WATERING` (relying strictly on `ADC1` + `USART2` telemetry), then executing a settling delay and `I2C1` `SWRST` bus recovery (`i2c1_recover()`) immediately after pump shutoff.
* **Fail-Safe Pump Boot State:** Configured the relay as Active-HIGH (`PUMP_PIN_ON = 1`, `PUMP_PIN_OFF = 0`) and pre-loaded `PD12` LOW prior to `GPIO_Init()`, guaranteeing the pump stays off across power-up and hardware resets.
* **Analog Noise & Calibration:** Added 8-sample ADC averaging and range clamping (`ADC_DRY_VAL = 2285`, `ADC_WET_VAL = 660` calibrated in air/water). Note that real potting mix retains trace conductivity and reads slightly wetter than open air, so thresholds can be adjusted at the top of `main.c` per soil type.

---

## Project Structure

```text
Irrigation_System/
├── Drivers/
│   ├── Inc/                # Custom bare-metal headers (GPIO, I2C, USART, ADC, DS1307, LCD)
│   └── Src/                # Custom bare-metal driver implementations
├── Src/                    # main.c (FSM, initialization, EMI-safe control loop)
├── Startup/                # STM32F407 startup assembly
├── media/
│   └── setup.jpg           # Breadboard hardware prototype photo
├── STM32F407VGTX_FLASH.ld  # Flash linker script
└── STM32F407VGTX_RAM.ld    # RAM linker script
```

---

## Build & Configuration Notes
1. Open the project in **STM32CubeIDE** and build for the `STM32F407VGTx` target.
2. To sync the DS1307 RTC to your PC's local clock via GCC's `__TIME__` macro, temporarily set `#define SET_RTC_TIME 1` in `Src/main.c`, flash once, then immediately set it back to `0` and re-flash so the battery-backed RTC preserves live time across resets.

## Future Improvements
* Migrate from breadboard wiring to a custom 2-layer PCB (KiCad) with screw terminals and a logic-level MOSFET + flyback diode + 100 nF ceramic noise-suppression network across the pump.
* Add hardware-timed interrupts (`TIMx`) to replace blocking millisecond delays and add non-blocking flag timeouts directly inside the `I2C1` driver.
