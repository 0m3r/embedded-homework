# Модуль 3.2 — STM32F411 ADC calibration

Потенціометр вимірюється через `ADC1_IN0`. Внутрішній `VREFINT` уточнює
фактичну `VDDA`, після чого програма порівнює ручний та калібрований
розрахунки напруги.

## Схема

```text
3.3 V ── крайній контакт потенціометра 10 кΩ
PA0   ── середній контакт
GND   ── крайній контакт

PA0 ── 100 нФ ── GND
```

Конденсатор підключений паралельно входу, не послідовно.

## Параметри

| Параметр | Значення |
| --- | --- |
| ADC | ADC1, channel 0, PA0 |
| Resolution | 12 bit, `0..4095` |
| Regular trigger | TIM2 TRGO, 10 Hz |
| VREFINT trigger | TIM5 TRGO, 10 Hz |
| VREFINT filter | moving average, 8 samples |
| Potentiometer filter | moving average, 8 samples |
| Nominal reference | 3300 mV |
| Calibrated reference | factory `VREFINT_CAL` |

## Формули

```text
VDDA       = VREFINT_CAL_RAW × 3300 / VREFINT_AVG_RAW
U_manual   = AVG8 × 3300 / 4095
U_cali     = AVG8 × VDDA / 4095
Error (%)  = |U_manual − U_cali| / U_cali × 100
```

Hardware output:

```text
 RAW | AVG8 | MANUAL mV | CALI mV | ERROR % | VREF | VDDA
-----+------+-----------+---------+---------+------+-----
2041 | 2041 |      1645 |    1635 |    0.61 | 1525 | 3281
3095 | 3095 |      2494 |    2481 |    0.52 | 1524 | 3283
4095 | 4095 |      3300 |    3283 |    0.52 | 1524 | 3283
```

Фактична `VDDA` становила `3281–3283 mV`; похибка номінального
розрахунку — приблизно `0.5–0.6%`.

## Результат sweep

![ADC calibration graph](results/adc-calibration.svg)

Графік побудовано з 451 виміру hardware log у діапазоні `RAW=0..4095`.
`VDDA` залишалася стабільною на рівні `3283–3285 mV`; різниця між
номінальним і каліброваним розрахунками майже лінійна та становить
приблизно `0.5%`.

## Архітектура

- `Core/Sensor/Potentiometer<8>` — AVG8, manual voltage та error;
- `Core/Analog/VrefCalibration<8>` — VREFINT averaging і VDDA;
- `Stm32/Hardware/AnalogInput` — regular/injected ADC та callbacks;
- `Stm32/Hardware/SamplingTimer` — TIM2/TIM5 TRGO.

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -p /dev/ttyUSB0 -b 115200
```
