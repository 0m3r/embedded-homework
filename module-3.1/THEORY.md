# Теорія — аналогові сигнали та ADC

ADC бере samples analog voltage та квантує їх у скінченну множину кодів.
Для 12 bit nominal range становить `0…4095`, але resolution не дорівнює
accuracy.

```text
sensor → conditioning → sample-and-hold → quantizer → digital code
```

## Sampling і aliasing

Sampling frequency має перевищувати подвійну найвищу frequency
band-limited signal. Практично потрібні запас і analog anti-alias
filter. Повільний LDR дозволяє низьку sample rate.

## Quantization

Ideal LSB:

```text
LSB = full-scale range / 2^N
```

Реальний результат також містить offset, gain error, nonlinearity,
reference variation, input noise і source-impedance error.

## Sensor divider

LDR у divider перетворює resistance на voltage. Орієнтація LDR визначає,
чи raw code зростає зі світлом. Без calibration це відносний sensor, не
lux meter.

## Відео

[![Як працює ADC](https://img.youtube.com/vi/wdRG6-vC-GY/hqdefault.jpg)](https://www.youtube.com/watch?v=wdRG6-vC-GY)

[![ADC](https://img.youtube.com/vi/HZaGeUaSTt4/hqdefault.jpg)](https://www.youtube.com/watch?v=HZaGeUaSTt4)
