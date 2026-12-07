# ESP32-S3 Arduino — LEDC tone generator

Пасивний зумер на `GPIO15` відтворює короткий фрагмент мелодії через
апаратний LEDC. Висота ноти задається частотою PWM, duty cycle — `50%`.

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

## Архітектура

```text
Note[] → Melody → Buzzer → IToneOutput → LedcTone → GPIO15
```

- `LedcTone` ізолює Arduino LEDC API;
- `Melody` працює як неблокуюча state machine;
- `Application::update()` викликається з `loop()`;
- scheduler оновлює мелодію кожні `50 ms`;
- `delay()` та окремі FreeRTOS tasks не використовуються.

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -b 115200
```
