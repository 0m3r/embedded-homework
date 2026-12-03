# Модуль 3.2 — ESP32-S3 Arduino ADC calibration

Arduino-варіант порівнює ручний розрахунок напруги з результатом
`analogReadMilliVolts()`, який використовує калібрування ESP32-S3.

## Схема

```text
3.3 V ── крайній контакт потенціометра 10 кΩ
GPIO4 ── середній контакт
GND   ── крайній контакт

GPIO4 ── 100 нФ ── GND
```

## Параметри

| Параметр | Значення |
| --- | --- |
| ADC | ADC1, GPIO4 |
| Resolution | 12 bit, `0..4095` |
| Attenuation | 11 dB |
| Nominal Vref | 1100 mV |
| Manual full scale | 3300 mV |
| Period | 100 ms |
| Filter | moving average, 8 samples |

## Формули та API

```cpp
raw = analogRead(GPIO4);
calibratedMillivolts = analogReadMilliVolts(GPIO4);
```

```text
U_manual  = AVG8 × 3300 / 4095
Error (%) = |U_manual − U_cali| / U_cali × 100
```

Hardware output:

```text
 RAW | AVG8 | MANUAL mV | CALI mV | ERROR %
-----+------+-----------+---------+--------
1839 | 1608 |      1296 |    1352 |    4.14
2917 | 2851 |      2298 |    2365 |    2.83
4095 | 4095 |      3300 |    3139 |    5.13
```

## Нелінійність

![ADC calibration graph](results/adc-calibration.svg)

Помітні зони:

- біля нуля — високий відносний шум;
- середина діапазону — manual voltage нижча за calibrated;
- верх діапазону — saturation, `RAW=4095` відповідає приблизно
  `3139 mV`, а не 3300 mV.

## Архітектура

- `Core/Sensor/Potentiometer<8>` — фільтрація та розрахунки;
- `Esp32/Hardware/AnalogInput` — Arduino ADC API;
- `Esp32/Application` — періодичне читання й таблиця.

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -b 115200
```
