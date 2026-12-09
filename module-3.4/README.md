# Модуль 3.4 — цифро-аналогове перетворення

STM32F411 не має вбудованого DAC, тому аналоговий сигнал наближено
формується апаратним PWM і RC-фільтром.

- [`THEORY.md`](THEORY.md) — DAC, R–2R і PWM з RC-фільтром.

## Classwork

- [`stm32`](classwork/stm32) — генерація музичних нот через
  `TIM2_CH2` на `PA1`, компоненти `Note`, `Buzzer` і `Melody`.
- [`esp32-arduino`](classwork/esp32-arduino) — LEDC на `GPIO15`,
  fixed tick у неблокуючому Arduino `loop()`.
- [`esp32-idf`](classwork/esp32-idf) — LEDC на `GPIO15`, fixed tick
  через `esp_timer`.

## Homework

- [`stm32`](homework/stm32) — завдання 2: неблокуючий синтезатор,
  який відтворює мелодію через hardware PWM.
- [`esp32-arduino`](homework/esp32-arduino) — завдання 2 через Arduino
  LEDC без `delay()`.
- [`esp32-idf`](homework/esp32-idf) — завдання 2 через ESP-IDF LEDC та
  `esp_timer`.
