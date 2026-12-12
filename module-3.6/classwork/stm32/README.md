# STM32F411 — EC11 і SG90

## Підключення

| Сигнал | STM32F411 |
| --- | --- |
| EC11 DT | `PB6 / TIM4_CH1` |
| EC11 CLK | `PB7 / TIM4_CH2` |
| EC11 VCC | `3.3 V` |
| SG90 Signal | `PA1 / TIM2_CH2` |
| UART log | `PA2 / USART2_TX` |

SG90 живиться від зовнішніх `5 V`. GND джерела, SG90, EC11 і STM32
мають бути з'єднані.

## Налаштування

Основні параметри містить
[`include/Stm32/Config.hpp`](include/Stm32/Config.hpp):

```cpp
constexpr std::uint16_t EncoderCountsPerDetent = 4;
constexpr std::uint16_t EncoderDegreesPerDetent = 5;
```

TIM4 працює в encoder mode X4. `IncrementalEncoder` перетворює hardware
counts на повні detents, а `EncoderServoController` змінює SG90 рівно на
`5°` після кожного механічного клацання.

## Збірка і прошивання

```bash
pio run
pio run --target upload
```
