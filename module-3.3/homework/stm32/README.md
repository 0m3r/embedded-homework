# STM32F411 — PWM-керування LED і DC-мотором

Один потенціометр задає яскравість LED та швидкість DC-мотора. Виходи
використовують окремі таймери, тому мають незалежні PWM-частоти.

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

Мотор:
PA3 ── резистор ── база 2N2222
2N2222 керує мотором від зовнішнього джерела живлення
GND джерела живлення ── GND STM32
Захисний діод підключений паралельно мотору
```

Мотор не можна підключати безпосередньо до GPIO. Потенціометр живиться
тільки від `3.3 V`.

## Параметри

| Вузол | Налаштування |
| --- | --- |
| Потенціометр | ADC1 channel 0, PA0, 12 bit |
| ADC trigger | TIM2 TRGO |
| Filter | moving average, 8 samples |
| LED PWM | TIM2 channel 2, PA1, 1 kHz |
| Motor PWM | TIM9 channel 2, PA3, 20 kHz |
| PWM levels | 1000 |
| VREFINT trigger | TIM5, 10 Hz |
| UART | USART2 TX, PA2, 115200 baud |

## Архітектура

```text
IPwmOutput
     ↑
PwmTimer × 2
  ↑         ↑
PwmLed    Motor
```

`PwmTimer` є STM32-реалізацією PWM. `PwmLed` реалізує `ILed` та додає
керування яскравістю. `Motor` надає керування швидкістю і зупинкою.
Апаратна конфігурація обох PWM-виходів зберігається у
`include/Stm32/Config.hpp`.

## Результат

UART виводить сире значення ADC, ковзне середнє, duty cycle обох
навантажень і калібровану напругу:

```text
 RAW | AVG8 | LED % | MOTOR % | CALI mV
-----+------+-------+---------+--------
```

Проєкт збирається для `blackpill_f411ce`.

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -p /dev/ttyUSB0 -b 115200
```
