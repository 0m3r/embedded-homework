# Модуль 3.2 — ESP32-S3 ESP-IDF ADC calibration

ESP-IDF-варіант читає потенціометр через ADC oneshot driver і перетворює
те саме RAW-значення в напругу через curve-fitting calibration.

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
| ADC | ADC1, channel 3, GPIO4 |
| Resolution | 12 bit, `0..4095` |
| Attenuation | 12 dB (нова назва 11 dB) |
| Nominal Vref | 1100 mV |
| Manual full scale | 3300 mV |
| Period | 100 ms |
| Filter | moving average, 8 samples |
| Calibration | ESP-IDF curve fitting |

## Калібрування

```cpp
adc_oneshot_read(unit, channel, &raw);
adc_cali_raw_to_voltage(calibration, raw, &calibratedMillivolts);
```

```text
U_manual  = AVG8 × 3300 / 4095
Error (%) = |U_manual − U_cali| / U_cali × 100
```

Hardware output:

```text
 RAW | AVG8 | MANUAL mV | CALI mV | ERROR %
-----+------+-----------+---------+--------
3077 | 3077 |      2480 |    2539 |    2.32
1995 | 1940 |      1563 |    1625 |    3.82
4095 | 4095 |      3300 |    3139 |    5.13
```

## Нелінійність

![ADC calibration graph](results/adc-calibration.svg)

За 299 hardware samples:

- `RAW < 500`: відносна похибка доходить приблизно до `10%`;
- `RAW 500–3000`: manual voltage нижча за calibrated на `40–70 mV`;
- `RAW > 3580`: знак відхилення змінюється;
- `RAW = 4095`: saturation, calibrated voltage `3139 mV`.

Це візуальна оцінка. Для точного INL потрібне зовнішнє еталонне джерело
напруги.

## Архітектура

- `Core/Sensor/Potentiometer<8>` — AVG8, manual voltage та error;
- `EspIdf/Hardware/AdcOneshot` — oneshot і curve-fitting calibration;
- `EspIdf/Application` — FreeRTOS period і таблиця.

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -b 115200
```
