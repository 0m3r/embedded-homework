# STM32F411 — потенціометр і SG90

## Підключення

| Компонент | STM32F411 |
| --- | --- |
| повзунок потенціометра через `R1 ≈ 1 kΩ` | `PA0 / ADC1_IN0` |
| SG90 Signal | `PA1 / TIM2_CH2` |
| USB–UART RX для логів | `PA2 / USART2_TX` |
| потенціометр | `3.3V` і `GND` |
| SG90 V+ | зовнішні `5 V` |
| SG90 GND | спільна GND |

`C1 104` (`100 nF`) підключається між `PA0` і GND після `R1`.

## Робота програми

- ADC читає 8 samples потенціометра кожні `20 ms`;
- готовий Core-компонент `MovingAverage<8>` згладжує покази;
- код ADC перетворюється на діапазон команди активного типу servo;
- кут перетворюється на імпульс `500…2400 µs`;
- `TIM2_CH2` формує PWM `50 Hz`;
- deadband позиційного servo задається в градусах;
- блокуючий `delay()` не використовується.

## Структура

- `Core/Analog` — перевикористані `IAnalogInput` і `MovingAverage`;
- `Core/Sensor/Potentiometer` — перевикористаний компонент потенціометра,
  скорочений до потрібних тут `raw` і `averageRaw`;
- `Core/Logging` — перевикористаний `ILogger`;
- `Application/ServoController` — зв’язування потенціометра з servo;
- `Core/Hardware/IPwmOutput` — перевикористаний PWM-інтерфейс;
- `Core/Hardware/IServo` — абстрактний servo-контракт;
- `Core/Hardware/PositionalServo` — позиція `0…180°`, deadband у градусах;
- `Core/Hardware/ContinuousServo` — швидкість `-1000…+1000`, deadband
  біля нейтралі у проміле;
- `Core/Hardware/Sg90` — конкретний компонент SG90: позиційний servo
  `180°` із періодом `20 ms`;
- `Stm32/Hardware` — HAL-драйвери `ADC1`, `TIM2` і `USART2`;
- `Stm32/Application` — зв’язування компонентів і логування;
- `Stm32/Platform` — clock та startup плати.

## Калібрування

Параметри налаштовуються у
[`include/Stm32/Config.hpp`](include/Stm32/Config.hpp):

```cpp
constexpr Sg90Config Servo{500, 2'400, 1};
constexpr ServoControllerConfig ServoController{0, 4'095, 20};
```

Для позиційного servo четверте поле — deadband у градусах: `1`, `2` тощо.
Для continuous-rotation servo куту немає; команда означає швидкість
`-1000…+1000`, а deadband задається у проміле біля нейтралі:

```cpp
constexpr ContinuousServoConfig Servo{
    500, 1'450, 2'400, 20, 20'000}; // 20‰ = 2%
```

Вибір реалізації зроблено compile-time:

```bash
pio run -e stm32f411
pio run -e stm32f411-continuous
```

1. Виміряти коди ADC у двох крайніх положеннях потенціометра та замінити
   `0` і `4095` у `ServoControllerConfig`.
2. Від’єднати механічне навантаження SG90.
3. Конфігурація викладача використовує `500…2400 µs`; перевіряти краї
   без механічного навантаження.
4. За потреби звужувати діапазон малими кроками. Зупинитися до появи
   гудіння, нагрівання або механічного упору.

Калібрування `VREFINT` тут не обов’язкове: потенціометр і ADC працюють
від спільної лінії `3.3 V`, тому вимірювання є ratiometric.

## Лог через USB–UART

Підключення:

```text
STM32 PA2  → RX адаптера
STM32 GND  → GND адаптера
```

Параметри: `115200`, `8N1`.

```bash
pio device monitor --port /dev/ttyUSB0 --baud 115200
```

Вихід із monitor: `Ctrl+C`.

Лог виводиться таблицею; заголовок повторюється кожні 20 рядків:

```text
 RAW | AVG8 | MODE | COMMAND | PULSE us
-----+------+-------+---------
2048 | 2047 |  POS |      90 |    1450
```

## Збірка і прошивання

```bash
pio run
pio run --target upload
```
