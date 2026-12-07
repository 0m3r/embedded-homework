# ESP32-S3 ESP-IDF — порівняння square та sine

Пасивний зумер на `GPIO15` відтворює Cantina Band двома способами:

1. hardware square wave зі змінною частотою LEDC;
2. синусоїда через `40 kHz` PWM carrier, sine LUT і sample rate `8 kHz`.

Кожен режим триває приблизно `11.5 s`, після чого мелодія запускається
з початку в іншому режимі.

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
Note[] → Melody → Buzzer → IToneOutput → PwmWaveformTone → GPIO15
                                             │
                                ┌────────────┴────────────┐
                                ↓                         ↓
                         Square LEDC              Sine LUT + PWM
```

`esp_timer` викликає `Melody::update()` із фіксованим періодом `50 ms`.
Для синусоїди інший periodic `esp_timer` оновлює duty cycle з частотою
`8 kHz`. RC-фільтр пригнічує carrier і залишає звукову waveform.
Застосунок не створює власного FreeRTOS task і не використовує
`vTaskDelay()`.

> На триконтактному buzzer-модулі синус звучить значно тихіше, бо його
> `S` зазвичай керує транзистором як цифровий вхід. Режим призначений
> передусім для спостереження waveform осцилографом. Для гучного синуса
> потрібні RC-вихід, аудіопідсилювач і динамік. Не підключайте `100 нФ`
> безпосередньо між GPIO та GND без послідовного резистора.

У Serial Monitor видно активний режим:

```text
Mode 1/2: hardware square wave
Mode 2/2: sine via 40 kHz PWM carrier
```

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -b 115200
```
