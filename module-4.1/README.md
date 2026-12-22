# Модуль 4.1 — UART

Модуль знайомить з асинхронним послідовним інтерфейсом UART: лініями
`TX/RX`, форматом кадру, baud rate, режимом `8N1`, помилками приймання та
способами обміну через polling, interrupts і DMA.

## Матеріали

- [`THEORY.md`](THEORY.md) — принцип роботи UART, часові діаграми,
  пропускна здатність, буферизація та діагностика;
- [`classwork`](classwork) — ESP32-S3 і STM32F411: UART та encoder
  керують кутом SG90 через один shared controller.
- [`homework`](homework) — двостороннє UART-керування LED кнопками між
  ESP32-S3 і STM32F411.
