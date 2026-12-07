# ESP32-S3 ESP-IDF — LEDC tone generator

Пасивний зумер на `GPIO15` відтворює короткий фрагмент мелодії через
апаратний LEDC.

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

`esp_timer` викликає `Melody::update()` із фіксованим періодом `50 ms`.
Застосунок не створює власного FreeRTOS task і не використовує
`vTaskDelay()`.

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -b 115200
```
