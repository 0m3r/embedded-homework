# Модуль 3.1 — домашня робота: SMA на STM32F411

WeAct BlackPill STM32F411CE вимірює напругу фоторезистивного подільника
через `ADC1_IN0` на `PA0`. Значення фільтруються простою ковзною
середньою `SMA16`. LED керується відфільтрованим значенням із двома
порогами гістерезису, тому не мерехтить біля межі.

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

За такого підключення більше світла зменшує опір LDR і підвищує напругу
на `PA0`. Не подавайте на analog input напругу нижче GND або вище 3.3 В.

LED:

```text
PA1 ── 220 Ω ──|>|── GND
```

UART adapter:

```text
PA2 (USART2 TX) ──> USB-UART RX
GND             ─── USB-UART GND
```

USART2 працює лише на передачу: `115200 8N1`, без flow control. `TXD`
адаптера та `PA3` не підключаються. Використовуйте лише 3.3-вольтовий
USB-UART adapter; 5 В можуть пошкодити STM32.

## Виконання завдання

- ADC resolution: 12 біт, коди `0..4095`;
- TIM2 hardware trigger: 50 samples/s;
- ADC conversion-complete interrupt;
- `SMA16`: проста ковзна середня 16 останніх вимірювань;
- `AVG16 < 2100`: темно, LED на `PA1` вмикається;
- `AVG16 > 2700`: світло, LED вимикається;
- між порогами LED зберігає попередній стан;
- report period: 500 мс;
- raw code, average, напруга, відносна освітленість і двійковий код;
- однаковий output через USB CDC та USART2;
- неблокуючий superloop без `delay()`.

`Core` містить незалежні від HAL абстракції `IAnalogInput`, `ILed` та
`ILogger`. `AnalogInput`, `Led` і `DebugLogger` реалізують їх через
STM32Cube HAL, USB CDC та USART2.

Приклад USB CDC output:

```text
 RAW | AVG16 |   mV | LIGHT | LED | 12-bit binary
-----+-------+------+-------+-----+--------------
2731 |  2724 | 2195 |  66 % | OFF | 101010101011
```

`LIGHT` — відносне значення `0..100%` для цієї схеми, а не фізична
освітленість у lux. Для lux потрібні характеристика конкретного LDR,
точний опір резистора та калібрування.

## Перетворення коду в напругу

Номінальна напруга живлення задана в `Stm32/Config.hpp`:

```cpp
constexpr std::uint32_t ReferenceMillivolts = 3'300;
```

Розрахунок:

```text
millivolts = averageRaw × 3300 / 4095
```

Ідеальний розмір одного кванта:

```text
LSB = 3300 mV / 4096 ≈ 0.806 mV
```

`3300 mV` є номінальним значенням VDDA. Для точніших результатів виміряйте
VDDA мультиметром і змініть `ReferenceMillivolts`.

## Архітектура

```text
TIM2 update, 50 Hz
  -> ADC1 external trigger, PA0
  -> ADC interrupt
  -> AnalogInput (latest sample only)
  -> IAnalogInput
  -> AnalogReader
  -> MovingAverage<16>
  -> Ldr
       -> divider normalization
       -> relative light %
       -> dark/light hysteresis
  -> Application
       -> LED PA1
  -> DebugLogger
       -> USB CDC
       -> USART2
```

ADC ISR лише зберігає sample і позначає його доступним. Усереднення,
гістерезис, GPIO та логування виконуються в main context.

`Core/Analog` не залежить від STM32 HAL:

- `IAnalogInput` — hardware contract;
- `MovingAverage` — reusable фільтр;
- `AnalogReader` — читання, усереднення і raw-to-millivolts conversion.
- `Ldr` — орієнтація подільника, relative light і гістерезис.

`Board` налаштовує HAL і system clock. Кожен adapter у `Stm32/Hardware`
сам ініціалізує свій peripheral: `AnalogInput` — PA0/ADC1/IRQ,
`SamplingTimer` — TIM2 TRGO, `Led` — PA1, `DebugLogger` — USART2/USB CDC.

## Збірка

```bash
pio run -e stm32f411
pio run -e stm32f411 -t upload
pio device monitor -p /dev/ttyUSB0 -b 115200
```

Прошивання використовує ST-Link. Логи одночасно передаються через USB CDC
та USART2.
