# Модуль 3.1 — домашня робота: SMA на ESP32-S3 Arduino

Arduino-варіант домашньої роботи. ESP32-S3 зчитує LDR через
`GPIO4/ADC1_CH3` викликом `analogRead()`, обчислює `SMA16` та керує LED
на `GPIO15` із гістерезисом.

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

## Алгоритм

- ADC resolution: 12 біт;
- sample period: `50 ms`;
- проста ковзна середня: 16 значень;
- `SMA < 2100`: темно, LED вмикається;
- `SMA > 2700`: світло, LED вимикається;
- між порогами попередній стан зберігається.

`Core` не залежить від Arduino. `Esp32/AnalogInput` і `Esp32/Led`
ізолюють `analogRead()` та GPIO API.

## Збірка

```bash
pio run -e esp32s3
pio run -e esp32s3 -t upload
pio device monitor -e esp32s3
```
