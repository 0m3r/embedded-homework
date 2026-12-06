# ESP32-S3 ESP-IDF — PWM-керування LED і DC-мотором

Потенціометр керує яскравістю LED та швидкістю DC-мотора. Два незалежні
LEDC timers дають різні PWM-частоти.

## Підключення

```text
Потенціометр:
3.3 V ── крайній контакт
GPIO4 ── середній контакт
GND   ── крайній контакт

LED:
GPIO5 ── 220–330 Ω ── анод LED
GND  ───────────────── катод LED

Мотор:
GPIO15 ── резистор ── база транзистора/вхід драйвера
GND ESP32 ── GND зовнішнього живлення
Захисний діод підключений паралельно мотору
```

Мотор не можна підключати безпосередньо до GPIO. Потенціометр живиться
тільки від `3.3 V`.

## Параметри

| Вузол | Налаштування |
| --- | --- |
| ADC | ADC1 channel 3, GPIO4, 12 bit |
| ADC calibration | ESP-IDF curve fitting |
| Filter | moving average, 8 samples |
| LED PWM | LEDC timer 0, channel 0, GPIO5, 1 kHz |
| Motor PWM | LEDC timer 1, channel 1, GPIO15, 20 kHz |
| PWM resolution | 10 bit |
| Log | ESP-IDF logger, 115200 baud |

## Архітектура

```text
AnalogInput → Potentiometer<8>
                       ├── PwmLed → LedcPwm → GPIO5
                       └── Motor  → LedcPwm → GPIO15
```

`Motor` і `PwmLed` є спільними Core-компонентами. Реалізації методів
винесені з `.hpp` у відповідні `.cpp`.

## Результат

```text
 RAW | AVG8 | LED % | MOTOR % | CALI mV
-----+------+-------+---------+--------
```

Схема перевірена на ESP32-S3: LED і мотор плавно керуються одним
потенціометром.

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -b 115200
```
