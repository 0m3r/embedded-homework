# Модуль 3.1 — Аналогові сигнали та АЦП

Приклади демонструють перетворення аналогової напруги від
фоторезистивного подільника у 12-бітний цифровий код.

- [`THEORY.md`](THEORY.md) — sampling, quantization та ADC.

## Homework

- [STM32F411: SMA та LED із гістерезисом](homework/stm32)
- [ESP32-S3: ADC1 oneshot, SMA та гістерезис](homework/esp32-idf)
- [ESP32-S3 Arduino: analogRead, SMA та гістерезис](homework/esp32-arduino)

Hardware logs показали чітко розділені ESP32-S3 діапазони: відкритий LDR
дає `SMA16 ≈ 3614`, повністю закритий — `≈2228`. Тому для ESP32-S3
використано калібровану гістерезисну пару `2700/3100`; STM32 зберігає
власні пороги `2100/2700`.

## Classwork

- [STM32F411 + фоторезистор](classwork/stm32)
