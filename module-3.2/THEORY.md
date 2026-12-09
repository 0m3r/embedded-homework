# Теорія — calibration та перетворення ADC

Формула `raw × 3.3 / 4095` — лише idealized approximation. ESP32-S3
потребує врахування attenuation, calibration curve та chip variation.

## Calibration pipeline

```text
raw code
  ↓ calibration characteristics
millivolts
  ↓ sensor transfer function
physical value
```

Calibration ADC не калібрує sensor. Після voltage conversion окремо
враховують divider tolerance, sensor offset, nonlinearity й temperature.

## Attenuation

Attenuation змінює measurable input range та характеристики похибки.
Вибирають найменше attenuation, яке покриває signal із запасом.
Electrical maximum GPIO не можна плутати з calibrated ADC range.

## ESP32-S3

ESP-IDF calibration driver може використовувати curve fitting або іншу
scheme, доступну target/eFuse. Код має перевіряти return status та
наявність calibration. Arduino `analogReadMilliVolts()` використовують
з configuration конкретної версії core.

## STM32

На STM32 `VREFINT` дозволяє оцінити фактичний VDDA за factory
calibration constant. Формулу й calibration address беруть із
reference manual/datasheet конкретного MCU.

## Відео

[![ADC calibration](https://img.youtube.com/vi/HZaGeUaSTt4/hqdefault.jpg)](https://www.youtube.com/watch?v=HZaGeUaSTt4)

[![ADC accuracy](https://img.youtube.com/vi/yKFivyyO1ps/hqdefault.jpg)](https://www.youtube.com/watch?v=yKFivyyO1ps)

## Офіційні джерела

- [ESP32-S3 ADC](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/adc/)
- [ESP32-S3 ADC calibration](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/adc/adc_calibration.html)
