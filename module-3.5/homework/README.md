# Homework — керування SG90 у пропорції 1:1

Потенціометр керує кутом SG90 у фізичній пропорції `1:1`. Повний хід
потенціометра `0…270°` перетворюється на його кут, а SG90 повторює спільну
частину діапазону `0…180°`. Ділянка `180…270°` обрізається до `180°`.

Реалізації:

- [`stm32`](stm32) — STM32F411, STM32Cube HAL;
- [`esp32-arduino`](esp32-arduino) — ESP32-S3, Arduino Core;
- [`esp32-idf`](esp32-idf) — ESP32-S3, ESP-IDF.

## Підключення

| Сигнал | STM32F411 | ESP32-S3 |
| --- | --- | --- |
| Потенціометр | `PA0 / ADC1_IN0` | `GPIO4 / ADC1_CH3` |
| SG90 Signal | `PA1 / TIM2_CH2` | `GPIO16 / LEDC` |
| Лог | USB CDC, `PA2 / USART2_TX` | USB Serial |

SG90 живиться від зовнішнього стабілізованого джерела `5–6 V`. GND
джерела, сервопривода і мікроконтролера мають бути з’єднані.

## Архітектура

```text
ADC → Potentiometer<8> → Application/ServoController
    → IServo → Sg90 → PositionalServo
    → IPwmOutput → hardware PWM → SG90
```

`ContinuousServo` демонструє альтернативну реалізацію `IServo` для
continuous-rotation servo з командою швидкості `-1000…1000`.

Усі варіанти використовують PWM `50 Hz`, період `20 ms`, pulse range
`500…2400 µs` і deadband `1°`.

## Лог

```text
 RAW | AVG8 | POT deg | SERVO deg | PULSE us
-----+------+---------+-----------+---------
2207 | 2207 |     146 |       146 |    2041
```
