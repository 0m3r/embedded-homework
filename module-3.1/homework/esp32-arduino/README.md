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
- `SMA < 2700`: темно, LED вмикається;
- `SMA > 3100`: світло, LED вимикається;
- між порогами попередній стан зберігається.

`Core` не залежить від Arduino та містить `IAnalogInput`, `ILed` і `ILogger`.
`Esp32/Hardware/AnalogInput`, `Esp32/Hardware/Led` та
`Esp32/Hardware/Logger` ізолюють `analogRead()`, GPIO і `Serial`.

## Результати й висновки

На відкритому LDR Arduino-варіант показав `SMA16 ≈ 3686`, LED залишався
вимкненим. Для тієї самої плати й схеми закритий LDR дає діапазон близько
`2200`, тому використано спільні калібровані пороги `2700/3100`.

```text
 RAW | AVG16 |   mV | LIGHT | LED | 12-bit binary
-----+-------+------+-------+-----+--------------
3687 |  3686 | 2970 |  90 % | OFF | 111001100111
```

SMA зменшує вплив одиничних коливань ADC, а два пороги не дозволяють LED
перемикатися багато разів біля межі.

## Збірка

```bash
pio run -e esp32s3
pio run -e esp32s3 -t upload
pio device monitor -e esp32s3
```
