# Теорія — hardware interrupts

Interrupt дозволяє peripheral асинхронно запросити увагу CPU. Processor
завершує/призупиняє поточний context, виконує ISR і повертається.

## GPIO trigger

- `RISING` — low-to-high;
- `FALLING` — high-to-low;
- `CHANGE` — обидва edges;
- level trigger — interrupt активний, доки зберігається level.

Доступні режими, pin mapping і electrical thresholds залежать від MCU.

## Правила ISR

- виконувати мінімальну bounded роботу;
- не використовувати `delay`;
- не робити blocking I/O або довге logging;
- clear/acknowledge interrupt source;
- передати flag, counter або timestamp у main loop/task;
- врахувати atomicity shared data;
- на ESP32 розміщувати critical ISR code/data в IRAM, коли цього вимагає
  API та cache-disabled context.

`volatile` не замінює atomic operation або critical section.

## Debounce

GPIO interrupt не усуває contact bounce. ISR може зафіксувати edge, але
підтвердження стабільного стану краще виконати timer/state machine у
main context. Не слід маскувати всі interrupts довгою затримкою.

## Platform differences

STM32 EXTI lines маршрутизуються через SYSCFG до NVIC. ESP32 має іншу
GPIO interrupt architecture та dual-core/RTOS context. Код, priority,
IRAM rules і safe API не переносяться буквально між платформами.

## Відео

[![Hardware interrupts](https://img.youtube.com/vi/zxs598fFxN8/hqdefault.jpg)](https://www.youtube.com/watch?v=zxs598fFxN8)
