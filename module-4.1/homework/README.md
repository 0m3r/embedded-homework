# Homework — UART між ESP32-S3 і STM32F411

Домашнє завдання модуля 4.1:

- кнопка ESP32 змінює стан LED на STM32;
- кнопка STM32 змінює стан LED на ESP32.

Кожне натискання після software debounce надсилає один байт `T`.
Приймач перемикає локальні світлодіоди.

## UART

Обидві плати мають логічні рівні `3.3 V`, тому резистивний дільник не
потрібен.

```text
ESP32-S3 GPIO9  TX ─────→ PA3 RX  STM32F411
ESP32-S3 GPIO10 RX ←───── PA2 TX  STM32F411
ESP32-S3 GND        ───── GND      STM32F411
```

Плати живляться окремо. `VCC` між ними не з'єднується.

## ESP32-S3

```text
GPIO4 ── button ── GND

GPIO5 ── 220–330 Ω ── LED anode
                         LED cathode ── GND
```

- кнопка: `GPIO4`, active-low, внутрішній pull-up;
- зовнішній LED: `GPIO5`, active-high;
- вбудований RGB LED: `GPIO48`, червоний канал;
- UART1: `GPIO9 TX`, `GPIO10 RX`, `115200 8N1`.

## STM32F411

```text
PB8 ── button ── GND

PA0 ── 220–330 Ω ── LED anode
                       LED cathode ── GND
```

- кнопка: `PB8`, active-low, внутрішній pull-up;
- зовнішній LED: `PA0`, active-high;
- вбудований LED: `PC13`, active-low;
- USART2: `PA2 TX`, `PA3 RX`, `115200 8N1`.

## Поведінка

```text
ESP button  → UART byte 'T' → STM external + onboard LED toggle
STM button  → UART byte 'T' → ESP external + onboard LED toggle
```

Debounce кнопок — `30 ms`. UART STM32 працює через interrupts і
статичні RX/TX ring buffers.

## Діагностика

ESP32 пише події через shared `ILogger` у USB Serial на `115200`:

```text
homework ready
button pressed
uart tx: T
uart rx: T; leds on
uart rx: T; leds off
```

На STM32 використано `NullLogger`, оскільки `USART2` зайнятий
міжплатним UART. Логування не змішується з протоколом.

## Build

```bash
pio run -e esp32homework
pio run -e stm32homework
```

## Upload

```bash
pio run -e esp32homework -t upload --upload-port <ESP_PORT>
pio run -e stm32homework -t upload
```

## Фізична перевірка

Перевірено на ESP32-S3 WROOM і STM32F411 BlackPill:

- UART loopback ESP32 `GPIO9 → GPIO10`;
- UART loopback STM32 `PA2 → PA3`;
- передача ESP32 → STM32;
- передача STM32 → ESP32.
