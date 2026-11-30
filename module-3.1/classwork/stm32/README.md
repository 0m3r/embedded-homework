# Модуль 3.1 — ADC і фоторезистор на STM32F411

WeAct BlackPill STM32F411CE вимірює напругу фоторезистивного подільника
через `ADC1_IN0` на `PA0`.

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

UART adapter:

```text
PA2 (USART2 TX) ──> USB-UART RX
GND             ─── USB-UART GND
```

USART2 працює лише на передачу: `115200 8N1`, без flow control. `TXD`
адаптера та `PA3` не підключаються. Використовуйте лише 3.3-вольтовий
USB-UART adapter; 5 В можуть пошкодити STM32.

## Що показує приклад

- ADC resolution: 12 біт, коди `0..4095`;
- sampling period: 10 мс, тобто 100 samples/s;
- moving average: 16 останніх вимірювань;
- report period: 500 мс;
- raw code, average, напруга, відносна освітленість і двійковий код;
- однаковий output через USB CDC та USART2;
- неблокуючий superloop без `delay()`.

Приклад USB CDC output:

```text
 RAW | AVG16 |   mV | LIGHT | 12-bit binary
-----+-------+------+-------+--------------
2731 |  2724 | 2195 |  66 % | 101010101011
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
PA0
  -> Stm32AnalogInput
  -> IAnalogInput
  -> AnalogReader
  -> MovingAverage<16>
  -> Application
  -> DebugLogger
       -> USB CDC
       -> USART2
```

`Core/Analog` не залежить від STM32 HAL:

- `IAnalogInput` — hardware contract;
- `MovingAverage` — reusable фільтр;
- `AnalogReader` — читання, усереднення і raw-to-millivolts conversion.

STM32-specific конфігурація ADC, GPIO та clock залишається у
`Stm32/Platform` і `Stm32/Hardware`.

## Збірка

```bash
pio run -e stm32f411
pio run -e stm32f411 -t upload
pio device monitor -b 115200
```

Прошивання використовує ST-Link. Логи одночасно передаються через USB CDC
та USART2.
