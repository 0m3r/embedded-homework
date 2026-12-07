# ESP32-S3 ESP-IDF — домашня робота: PWM-синтезатор

## Обране завдання

**Завдання 2:** синтезатор на дві, три або більше нот для відтворення
простої мелодії.

ESP32-S3 відтворює короткий фрагмент Imperial March через LEDC PWM на
`GPIO15`. Вбудованого DAC у ESP32-S3 немає.

## Підключення

```text
GPIO15 ── 1 кΩ ──┬── S
                  │
                100 нФ (104)
                  │
                 GND

3.3 V ─────────────── +
GND ───────────────── -
```

## Реалізація

```text
Note[] → Melody → Buzzer → IToneOutput → LedcTone → GPIO15
```

- LEDC timer/channel генерує PWM із `50%` duty cycle;
- `esp_timer` забезпечує fixed tick `50 ms`;
- власний FreeRTOS task не створюється;
- `vTaskDelay()` не використовується;
- Core-компоненти спільні з Arduino та STM32.

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -b 115200
```
