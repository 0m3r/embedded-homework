# Homework — калібрування ADC

У каталозі зібрано три способи перетворення ADC-коду потенціометра у
напругу:

- [`stm32`](stm32) — STM32F411, factory `VREFINT_CAL`;
- [`esp32-arduino`](esp32-arduino) — ESP32-S3, `analogReadMilliVolts()`;
- [`esp32-idf`](esp32-idf) — ESP32-S3, ADC curve-fitting calibration.

Кожна реалізація порівнює простий розрахунок із номінальною опорною
напругою та результат штатного калібрування платформи.

## Загальний алгоритм

```text
potentiometer → 12-bit ADC → moving average (8 samples)
                                  ├── manual voltage
                                  ├── calibrated voltage
                                  └── relative error
```

```text
U_manual = AVG8 × 3300 / 4095
Error    = |U_manual − U_calibrated| / U_calibrated × 100%
```

`Potentiometer<8>` містить спільну фільтрацію, ручний розрахунок і
похибку. Отримання calibrated voltage ізольоване у платформному
`AnalogInput`.

## Порівняння реалізацій

| Параметр | STM32 | ESP32 Arduino | ESP32 ESP-IDF |
| --- | --- | --- | --- |
| ADC input | `PA0`, ADC1 CH0 | `GPIO4`, ADC1 | `GPIO4`, ADC1 CH3 |
| Sampling | TIM2 TRGO, 10 Hz | software, 100 ms | oneshot, 100 ms |
| Filter | AVG8 | AVG8 | AVG8 |
| Calibration | `VREFINT_CAL` | `analogReadMilliVolts()` | curve fitting |
| Extra result | calculated `VDDA` | calibrated mV | calibrated mV |
| Observed full scale | `≈3283 mV` VDDA | `≈3139 mV` | `≈3139 mV` |

### STM32F411

Окремі hardware timers запускають вимірювання потенціометра та
`VREFINT`. Factory calibration value разом із відфільтрованим
`VREFINT` дозволяє оцінити фактичну `VDDA`:

```text
VDDA = VREFINT_CAL_RAW × 3300 / VREFINT_AVG_RAW
```

**Переваги:** прозора формула, фактичне вимірювання живлення, точний
hardware trigger, мінімальна залежність від зовнішньої калібрувальної
таблиці.

**Недоліки:** складніша ADC-конфігурація, додатковий канал і timer,
результат залежить від factory calibration та стабільності `VREFINT`.

### ESP32-S3 Arduino

`analogRead()` повертає RAW, а `analogReadMilliVolts()` приховано
застосовує підтримуване Arduino Core калібрування ESP32.

**Переваги:** найпростіший API, calibrated voltage доступна одним
викликом, зручно для швидкого прототипу.

**Недоліки:** механізм калібрування прихований, менше контролю над ADC
driver, два окремі виклики читання можуть відповідати не абсолютно
однаковому sample.

### ESP32-S3 ESP-IDF

Oneshot driver повертає RAW, після чого те саме значення передається в
`adc_cali_raw_to_voltage()`. Curve fitting враховує нелінійність ADC.

**Переваги:** RAW і calibrated voltage походять з одного sample, явна
calibration scheme, контроль помилок через `esp_err_t`.

**Недоліки:** більше коду й ресурсів, calibration handle потребує
ініціалізації та очищення, API залежить від версії ESP-IDF.

## Практичні результати

- STM32 показав фактичну `VDDA ≈ 3281–3285 mV`; похибка номінального
  розрахунку становила близько `0.5–0.6%`.
- ESP32-S3 має помітну нелінійність: найбільша відносна похибка виникає
  біля нуля, а верхній діапазон насичується.
- На ESP32 `RAW=4095` відповідав приблизно `3139 mV`, тому формула
  `RAW × 3300 / 4095` не описує реальну характеристику повністю.

Графіки побудовані з hardware logs утилітою
[`tools/plot_adc.py`](tools/plot_adc.py). Вона створює SVG із manual/calibrated
voltage, calibration residual і relative error без сторонніх Python
залежностей.

## Переваги спільного підходу

- однакова математика й формат результату на всіх платформах;
- calibration API ізольований від Core;
- легко порівняти номінальну модель із реальною характеристикою ADC;
- кожен проєкт збирається незалежно через PlatformIO.

Компроміс — спільні Core-файли дублюються між standalone-проєктами.
Крім того, штатне калібрування покращує оцінку напруги, але не замінює
зовнішній прецизійний еталон для вимірювання INL/DNL. Детальні формули,
графіки та команди запуску наведені в README кожної реалізації.
