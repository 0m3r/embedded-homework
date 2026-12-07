# ESP32-S3 Arduino — домашня робота: PWM-синтезатор

## Обране завдання

**Завдання 2:** синтезатор на дві, три або більше нот для відтворення
простої мелодії.

ESP32-S3 відтворює короткий вступ Star Wars Main Theme через LEDC PWM
на `GPIO15`. Вбудованого DAC у ESP32-S3 немає.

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

- `Note` зберігає частоту та тривалість;
- `Melody` керує нотами, паузами й повтором;
- `Buzzer` не залежить від Arduino;
- `LedcTone` змінює частоту hardware LEDC;
- fixed tick — `50 ms`;
- `delay()` та окремі FreeRTOS tasks відсутні.

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -b 115200
```
