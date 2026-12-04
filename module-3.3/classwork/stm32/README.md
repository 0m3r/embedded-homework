# STM32F411 — потенціометр керує яскравістю LED

Положення потенціометра читається 12-бітним ADC, фільтрується через
`AVG8` і перетворюється на duty cycle апаратного PWM.

## Підключення

```text
Потенціометр:
3.3 V ── крайній контакт
PA0   ── середній контакт
GND   ── крайній контакт

LED:
PA1 ── 220–330 Ω ── анод LED
GND ──────────────── катод LED

UART:
PA2 (USART2_TX) ── RX USB-UART
GND              ── GND USB-UART
```

## Параметри

| Вузол | Налаштування |
| --- | --- |
| ADC | ADC1 channel 0, PA0, 12 bit |
| ADC trigger | TIM2 TRGO, 10 Hz |
| Filter | moving average, 8 samples |
| PWM | TIM5 channel 2, PA1 |
| PWM frequency | 1 kHz |
| PWM levels | 1000 |
| UART | USART2 TX, PA2, 115200 baud |

TIM5 має counter clock `1 MHz`:

```text
fPWM = fTIM / ((PSC + 1) × (ARR + 1))
     = 96 MHz / (96 × 1000)
     = 1 kHz

PSC = 95
ARR = 999
CCR2 = AVG8 × 1000 / 4095
```

Приклади:

```text
AVG8 = 0    → CCR2 = 0    → duty = 0%
AVG8 = 2048 → CCR2 ≈ 500  → duty ≈ 50%
AVG8 = 4095 → CCR2 = 1000 → duty = 100%
```

TIM5 update event також запускає injected-вимірювання `VREFINT`.

## Log

```text
 RAW | AVG8 | DUTY % | CALI mV | VREF | VDDA
-----+------+--------+---------+------+-----
   0 |    0 |   0.00 |       0 | 1525 | 3281
```

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -p /dev/ttyUSB0 -b 115200
```
