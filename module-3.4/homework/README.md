# Homework — PWM-синтезатор для пасивного зумера

У каталозі зібрано три реалізації домашнього завдання Module 3.4:

- [`stm32`](stm32) — STM32F411 з STM32Cube HAL;
- [`esp32-arduino`](esp32-arduino) — ESP32-S3 з Arduino Core;
- [`esp32-idf`](esp32-idf) — ESP32-S3 з ESP-IDF.

Обрано **завдання 2**: реалізувати синтезатор на дві, три або більше
нот для відтворення простої мелодії. Для демонстрації повторного
використання Core кожна платформа має власний фрагмент:

- STM32 — Imperial March;
- ESP32 Arduino — Star Wars Main Theme;
- ESP32 ESP-IDF — Cantina Band.

STM32F411 та ESP32-S3 не мають вбудованого DAC. Звук генерується
апаратним PWM зі змінною частотою та duty cycle близько `50%`.

## Підключення

Триконтактний пасивний зумер:

```text
PWM GPIO ── 1 кΩ ──┬── S
                    │
                  100 нФ (104)
                    │
                   GND

3.3 V ───────────────── +
GND ─────────────────── -
```

| Платформа | PWM GPIO |
| --- | --- |
| STM32F411 | `PA1`, `TIM2_CH2` |
| ESP32-S3 Arduino | `GPIO15`, LEDC channel 0 |
| ESP32-S3 ESP-IDF | `GPIO15`, LEDC timer 0 / channel 0 |

Конденсатор із маркуванням `104` має ємність `100 нФ`. Для
`R = 1 кΩ` частота зрізу RC-фільтра:

```text
fc = 1 / (2πRC) ≈ 1.59 кГц
```

## Загальний принцип

Кожна музична нота відповідає певній частоті:

| Нота | Частота |
| --- | ---: |
| F4 | 349 Hz |
| G♯4 | 415 Hz |
| A4 | 440 Hz |
| C5 | 523 Hz |
| E5 | 659 Hz |
| F5 | 698 Hz |

Апаратний timer або LEDC генерує PWM із частотою поточної ноти.
Тривалість визначає, коли `Melody` повинна перейти до паузи та наступної
ноти.

```text
Note[] → Melody → Buzzer → IToneOutput → hardware PWM → buzzer
```

## Спільні компоненти

Платформонезалежна логіка розташована у `include/Core/Audio` та
`src/Core/Audio`:

- `Note` — частота та тривалість однієї ноти;
- `Buzzer` — запуск і зупинка звуку;
- `Melody` — state machine для нот, пауз і повторення;
- `IToneOutput` — інтерфейс hardware PWM adapter.

`Melody` не використовує блокуючі затримки. Метод `update()` порівнює
поточний час із початком активної фази:

```text
Note → Gap → Next note → ... → Repeat delay → First note
```

Операція `now - phaseStarted` коректно працює навіть після переповнення
32-бітного лічильника часу.

## Порівняння реалізацій

| Параметр | STM32 | ESP32 Arduino | ESP32 ESP-IDF |
| --- | --- | --- | --- |
| PWM peripheral | TIM2 CH2 | LEDC | LEDC |
| Output | PA1 | GPIO15 | GPIO15 |
| Duty cycle | 50% | 50% | 50% |
| Time source | `HAL_GetTick()` | `millis()` | `esp_timer_get_time()` |
| Scheduler | main superloop | Arduino `loop()` | periodic `esp_timer` |
| Tick | SysTick, 1 ms | fixed 50 ms | fixed 50 ms |
| Melody | Imperial March | Main Theme | Cantina Band |
| Blocking delay | немає | немає | немає |
| Custom FreeRTOS task | немає | немає | немає |

### STM32F411

`ToneTimer` визначає реальну частоту timer clock через RCC, налаштовує
counter frequency на `1 MHz` і змінює `ARR` для кожної ноти:

```text
ARR = fcounter / fnote − 1
CCR = (ARR + 1) / 2
```

Для A4 (`440 Hz`):

```text
ARR ≈ 1 000 000 / 440 − 1 ≈ 2272
CCR ≈ 1136
```

**Переваги:**

- прямий контроль timer clock, prescaler, ARR і CCR;
- точний hardware PWM із мінімальним навантаженням CPU;
- main loop залишається неблокуючим;
- код не залежить від Arduino або FreeRTOS.

**Недоліки:**

- більше HAL-коду;
- GPIO залежить від alternate function конкретного таймера;
- clock tree потрібно враховувати під час перенесення на іншу STM32.

### ESP32-S3 Arduino

`LedcTone` використовує `ledcAttachChannel()` та `ledcWriteTone()`.
`Application::update()` перевіряє `millis()` і оновлює `Melody` кожні
`50 ms`.

**Переваги:**

- найпростіша ініціалізація LEDC;
- короткий і зрозумілий hardware adapter;
- швидке прототипування та Serial debug;
- немає `delay()`.

**Недоліки:**

- частина конфігурації LEDC прихована Arduino Core;
- API залежить від версії Arduino-ESP32;
- точність scheduler залежить від частоти виклику `loop()`.

### ESP32-S3 ESP-IDF

`LedcTone` явно конфігурує LEDC timer, channel, resolution та GPIO.
Periodic `esp_timer` викликає `Melody::update()` кожні `50 ms`.
Застосунок не створює окремого FreeRTOS task.

**Переваги:**

- явний контроль LEDC timer і channel;
- стабільний periodic tick, незалежний від application loop;
- помилки ініціалізації повертаються як `esp_err_t`;
- добра основа для розширення ESP-IDF firmware.

**Недоліки:**

- більше boilerplate, ніж в Arduino;
- callback виконується в системному `esp_timer` task, тому він має бути
  коротким і неблокуючим;
- складніші CMake та SDK configuration.

## Переваги спільної архітектури

- однакові `Note`, `Buzzer` і `Melody` на трьох платформах;
- hardware API ізольоване через `IToneOutput`;
- мелодію можна змінити без модифікації timer/LEDC driver;
- нова платформа потребує лише власного tone-output adapter;
- кожен standalone-проєкт збирається незалежно.

Компроміс — Core-файли дублюються між standalone-проєктами. Це спрощує
перевірку кожної домашньої роботи окремо, але в production-проєкті Core
краще винести в окрему бібліотеку.

## Важливе обмеження

Поточна реалізація генерує прямокутний PWM із частотою ноти. Це
підходить для пасивного зумера, але не є повноцінним синтезом аналогової
синусоїди. Для якіснішого звуку потрібні високочастотний PWM carrier,
таблиця амплітуд, phase accumulator і відповідний low-pass filter або
зовнішній DAC.

Детальні команди запуску та платформні пояснення наведені у README
кожної реалізації.
