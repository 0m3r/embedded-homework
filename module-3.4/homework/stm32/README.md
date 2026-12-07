# STM32F411 — домашня робота: PWM-синтезатор

## Обране завдання

**Завдання 2:** реалізувати синтезатор на дві, три або більше нот для
відтворення простої мелодії.

STM32F411 генерує музичні ноти апаратним PWM на `PA1/TIM2_CH2`.
Компонент `Melody` неблокуюче відтворює короткий фрагмент Imperial
March, змінюючи частоту `ToneTimer`.

STM32F411 не має вбудованого DAC. У цій роботі PWM разом із RC-фільтром
використовується як його спрощена альтернатива.

## Підключення

Триконтактний пасивний зумер:

```text
PA1 (TIM2_CH2) ── 1 кΩ ──┬── S
                          │
                        100 нФ
                          │
                         GND

3.3 V ─────────────────────── +
GND ───────────────────────── -
```

UART log:

```text
PA2 (USART2_TX) ── RX USB-UART
GND              ── GND USB-UART
```

Маркування конденсатора `104` означає `100 нФ`. Частота зрізу фільтра:

```text
fc = 1 / (2πRC)
   = 1 / (2π × 1 кΩ × 100 нФ)
   ≈ 1.59 кГц
```

## Розрахунок частоти ноти

`ToneTimer` налаштовує counter frequency на `1 MHz`. Для кожної ноти:

```text
ARR = fcounter / fnote − 1
CCR = (ARR + 1) / 2
```

Для ноти A4 (`440 Hz`):

```text
ARR ≈ 1 000 000 / 440 − 1 ≈ 2272
CCR ≈ 1136
```

Duty cycle дорівнює приблизно `50%`.

## Архітектура

```text
Note[] → Melody → Buzzer → IToneOutput → ToneTimer → TIM2_CH2
```

- `Note` — частота та тривалість однієї ноти;
- `Buzzer` — платформонезалежне керування звуком;
- `Melody` — послідовність нот, паузи та повторення;
- `IToneOutput` — hardware contract;
- `ToneTimer` — STM32 HAL adapter для `TIM2_CH2`;
- `Application` — ініціалізація та координація компонентів.

`Melody` не використовує `HAL_Delay()`. Метод `update()` перевіряє
`HAL_GetTick()`, тому main loop залишається неблокуючим.

Реалізація також не створює FreeRTOS tasks. Усі переходи між нотами,
короткими паузами та затримкою перед повтором виконує state machine
компонента `Melody`.

## Структура

```text
include/Core/Audio/       # Note, Buzzer, Melody, IToneOutput
src/Core/Audio/           # реалізації Core-компонентів
include/Stm32/Hardware/   # ToneTimer і UART logger
src/Stm32/Hardware/       # STM32 HAL adapters
include/Stm32/Application/
src/Stm32/Application/
```

Старі компоненти ADC, LED, motor та USB CDC у цей standalone-проєкт не
включені.

## Результат

Проєкт перевірено як окремий PlatformIO firmware:

```text
Environment: stm32f411
RAM:   368 bytes (0.3%)
Flash: 7496 bytes (1.4%)
Build: SUCCESS
Upload: ST-Link
```

Після запуску мелодія відтворюється циклічно, між нотами є пауза
`50 ms`, між повторами — `2000 ms`.

## Запуск

```bash
pio run
pio run -t upload
pio device monitor -p /dev/ttyUSB0 -b 115200
```
