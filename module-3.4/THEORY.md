# Теорія — DAC і синтез аналогового сигналу

DAC перетворює digital code на voltage/current. Ideal unipolar DAC:

```text
Vout ≈ Vref × code / (2^N − 1)
```

Реальні DAC мають offset, gain error, INL/DNL, settling time та output
drive limits.

## R–2R ladder

R–2R використовує лише `R` і `2R`, а bits комутують гілки до reference
або ground. Точність сильно залежить від matching resistors і output
buffer. GPIO timing skew може створювати glitches під час зміни code.

## PWM + low-pass filter

Якщо MCU не має DAC:

```text
PWM → RC low-pass → приблизна analog voltage
```

Cutoff вибирають значно нижче PWM carrier, але вище bandwidth корисного
signal. Компроміс: менший ripple означає повільніший response. Load
змінює RC і може вимагати buffer.

## ESP32 variants

Original ESP32 має internal 8-bit DAC на визначених pins. ESP32-S3 його
не має. Код і pinout original ESP32 не переносять на ESP32-S3; для
нього використовують PWM+filter, I²S/external codec або external DAC.

STM32F411 також не має general-purpose DAC, тому проєкт використовує
hardware PWM для tone generation.

## Audio і buzzer

Passive piezo потребує waveform заданої frequency. Active buzzer уже
має generator і керується простим ON/OFF. Square wave через PWM не є
sine wave; спектр містить odd harmonics.

## Відео

[![R–2R DAC](https://img.youtube.com/vi/Y2OPnrgb0pY/hqdefault.jpg)](https://www.youtube.com/watch?v=Y2OPnrgb0pY)

[![DAC basics](https://img.youtube.com/vi/_CeLMSYjNjs/hqdefault.jpg)](https://www.youtube.com/watch?v=_CeLMSYjNjs)

[![ESP32 DAC](https://img.youtube.com/vi/bRjIL4NjwPg/hqdefault.jpg)](https://www.youtube.com/watch?v=bRjIL4NjwPg)

[![PWM and filtering](https://img.youtube.com/vi/otoux_SXL8E/hqdefault.jpg)](https://www.youtube.com/watch?v=otoux_SXL8E)
