# Модуль 3.2 — калібрування ADC на STM32F411

WeAct BlackPill STM32F411CE вимірює LDR через `ADC1_IN0` та уточнює
фактичну напругу `VDDA` за внутрішнім каналом `VREFINT`.

## Підключення

```text
3.3 V
  │
 LDR
  │
  ├──────── PA0 (ADC1_IN0)
  │
 10 kΩ
  │
 GND
```

```text
PA1 ── 220 Ω ──|>|── GND

PA2 (USART2 TX) ──> USB-UART RX
GND             ─── USB-UART GND
```

USART2: `115200 8N1`, лише передача. USB-UART повинен мати логічні рівні
3.3 В.

## Робота програми

- TIM2 TRGO запускає regular ADC conversion LDR із частотою 50 Гц;
- TIM5 TRGO запускає injected ADC conversion `VREFINT` із частотою 10 Гц;
- `MovingAverage<16>` фільтрує значення LDR;
- `VrefCalibration<8>` усереднює вісім значень `VREFINT`;
- заводське `VREFINT_CAL` використовується для розрахунку `VDDA`;
- LED на `PA1` працює з гістерезисом `2100/2700`;
- таблиця надсилається через USART2 та USB CDC кожні 500 мс.

## Калібрування

Заводське значення `VREFINT_CAL` записане виробником при відомій напрузі
живлення. Поточна `VDDA` обчислюється так:

```text
VDDA = VREFINT_CAL_RAW × VREFINT_CAL_VREF / VREFINT_AVG_RAW
```

Напруга LDR до і після калібрування:

```text
NOM_mV = AVG16 × 3300 / 4095
CAL_mV = AVG16 × VDDA / 4095
DIFF   = CAL_mV - NOM_mV
```

Фактичний output плати:

```text
 RAW | AVG16 | VREF | VDDA | NOM mV | CAL mV | DIFF | LED
-----+-------+------+------+--------+--------+------+-----
3098 |  3098 | 1525 | 3281 |   2496 |   2482 |  -14 | OFF
```

Отримана `VDDA` становить приблизно `3281–3283 mV`; калібрування змінює
розраховану напругу LDR на `−12…−14 mV`.

## Архітектура

```text
TIM2, 50 Hz -> ADC1 regular PA0 -> AnalogInput -> AnalogReader
                                                -> MovingAverage<16>
                                                -> Ldr -> LED

TIM5, 10 Hz -> ADC1 injected VREFINT -> AnalogInput
                                      -> VrefCalibration<8>
                                      -> calibrated VDDA
```

Розділення відповідальності:

- `Core/Analog/VrefCalibration.hpp` — HAL-незалежні averaging і формула;
- `Stm32/Hardware/AnalogInput` — ADC configuration, interrupts і callbacks;
- `Stm32/Hardware/SamplingTimer` — TIM2/TIM5 TRGO;
- `Stm32/Application` — композиція, LED і таблиця.

Injected callback виконує лише читання ADC та оновлення калібрування.
Форматування й передача логу залишаються в main context.

## Збірка

```bash
pio run -e stm32f411
pio run -e stm32f411 -t upload
pio device monitor -p /dev/ttyUSB0 -b 115200
```

Прошивання використовує ST-Link.
