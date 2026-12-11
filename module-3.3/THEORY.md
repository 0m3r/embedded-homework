# Теорія — PWM і керування потужністю

PWM перемикає digital output між LOW і HIGH. Average energy у
навантаженні регулює duty cycle:

```text
duty = tHIGH / period
frequency = 1 / period
```

![PWM із duty cycle 25%, 50% і 75%](docs/pwm-duty-cycle.svg)

Це не справжня analog voltage: миттєвий signal залишається digital.
RC filter може виділити average лише для відповідного load і bandwidth.

## Frequency та resolution

Timer clock ділиться між period ticks. Вища PWM frequency зазвичай
залишає менше ticks, тому знижує duty resolution. Реальні допустимі
комбінації перевіряють у driver.

- LED: frequency вище видимого flicker;
- motor: часто ultrasonic range, якщо driver і motor це підтримують;
- servo: pulse-width protocol, не звичайне power PWM.

## Power stage

Motor не підключають до GPIO. Logic-level MOSFET, flyback path,
decoupling і power supply розраховують за running/stall current.
PWM вимикає/вмикає ключ, а не живить motor через MCU.

## ESP32-S3

ESP32-S3 не має вбудованого general-purpose analog DAC. LEDC генерує
hardware PWM; конкретний API залежить від ESP-IDF/Arduino core version.

## Відео

[![PWM](https://img.youtube.com/vi/6PXtkltj5Ec/hqdefault.jpg)](https://www.youtube.com/watch?v=6PXtkltj5Ec)

[![PWM motor control](https://img.youtube.com/vi/UPTU6nYSaMo/hqdefault.jpg)](https://www.youtube.com/watch?v=UPTU6nYSaMo)
