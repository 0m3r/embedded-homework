# Модуль 3.3 — PWM

- [`THEORY.md`](THEORY.md) — frequency, resolution і power stage.

## Classwork

- [`stm32`](classwork/stm32) — керування яскравістю LED потенціометром:
  ADC на `PA0`, hardware PWM `TIM5_CH2` на `PA1`, UART log на `PA2`.

## Homework

- [`stm32`](homework/stm32) — потенціометр керує LED і DC-мотором:
  LED PWM `TIM2_CH2` на `PA1` (`1 kHz`), motor PWM `TIM9_CH2` на `PA3`
  (`20 kHz`), ADC на `PA0`, UART log на `PA2`.
- [`esp32-arduino`](homework/esp32-arduino) — ESP32-S3 Arduino:
  ADC `GPIO4`, LED PWM `GPIO5` (`1 kHz`), motor PWM `GPIO15` (`20 kHz`).
- [`esp32-idf`](homework/esp32-idf) — ESP32-S3 ESP-IDF:
  ADC `GPIO4`, LEDC timer 0 на `GPIO5`, LEDC timer 1 на `GPIO15`.
