# Модуль 3.1 — домашня робота: SMA на ESP32-S3

ESP32-S3 зчитує LDR через `ADC1` у режимі oneshot, фільтрує значення
простою ковзною середньою `SMA16` та керує LED із гістерезисом.

## Підключення

```text
3.3 V
  │
 LDR
  │
  ├──────── GPIO4 (ADC1_CH3)
  │
 10 kΩ
  │
 GND

GPIO15 ── 220 Ω ──|>|── GND
```

Усі компоненти мають спільний `GND`. На ADC не можна подавати напругу
нижче `GND` або вище `3.3 V`. За такого подільника більше світла дає
більший ADC code.

## Алгоритм

- ADC1 oneshot, 12 біт;
- sample period: `50 ms`;
- `SMA16`;
- `SMA < 2100`: темно, LED вмикається;
- `SMA > 2700`: світло, LED вимикається;
- між порогами попередній стан зберігається.

ESP-IDF API та GPIO ізольовані в `EspIdf/`. Спільні `IAnalogInput`,
`AnalogReader`, `MovingAverage<16>` і `Ldr` у `Core/` не залежать від
конкретного мікроконтролера.

## Збірка

```bash
pio run -e esp32s3
pio run -e esp32s3 -t upload
pio device monitor -e esp32s3
```
