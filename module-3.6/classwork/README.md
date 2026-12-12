# Classwork — EC11 керує SG90

STM32F411 classwork: керування положенням SG90 механічним
інкрементальним енкодером EC11.

## Потік даних

```text
EC11 A/B
  → TIM4 hardware encoder mode X4
  → EncoderTimer
  → IncrementalEncoder
  → EncoderServoController
  → Sg90
  → TIM2 PWM
```

## Підключення

| Сигнал | STM32F411 | Функція |
| --- | --- | --- |
| Encoder DT | `PB6` | `TIM4_CH1`, AF2 |
| Encoder CLK | `PB7` | `TIM4_CH2`, AF2 |
| Encoder VCC | `3.3 V` | живлення логіки |
| Encoder GND | `GND` | спільна земля |
| SG90 signal | `PA1` | `TIM2_CH2`, AF1 |
| Debug TX | `PA2` | `USART2_TX`, AF7 |

SG90 живиться від окремого джерела `5 V`. Земля джерела, сервопривода,
енкодера та STM32 має бути спільною. Біля SG90 встановлюється bulk
capacitor; послідовний `220 Ω` у signal line допустимий.

## Архітектура

- `Core/Hardware/IEncoderCounter` — platform-independent counter
  interface;
- `Core/Sensor/IEncoder` — мінімальний контракт енкодера для application;
- `Core/Sensor/IncrementalEncoder` — signed position, limits і
  counts-to-detents conversion;
- `Stm32/Hardware/EncoderTimer` — TIM4 quadrature adapter;
- `Application/EncoderServoController` — classwork use-case
  encoder-to-servo;
- `Core/Hardware/Sg90` — positional servo model;
- `Stm32/Hardware/PwmTimer` — TIM2 PWM output.

`Core` не залежить від STM32 HAL. Конкретні GPIO й timers задані в
`Stm32/Config.hpp`.

## Параметри classwork

```text
encoder mode       X4
counts per detent  4
degrees per detent 5°
position           0…144 counts
servo angle        0…180°
servo PWM          50 Hz
servo pulse        500…2400 µs
```

Початкова logical position — `90°`. TIM4 рахує всі переходи A/B
апаратно; application опитує лише counter delta. Servo змінює кут після
повного detent: одне механічне клацання дорівнює `5°`.

## Логи

UART2 TX (`PA2`, `115200 8N1`) показує:

```text
COUNT | DELTA | DETENT | DIR | ANGLE | PULSE us
```

Фізичний знак напрямку залежить від монтажу та порядку `DT/CLK`.

## Build

```bash
cd stm32
pio run
pio run --target upload
```
