# Classwork — UART та encoder керують SG90

Classwork відтворює teacher-приклад на STM32F411 і ESP32-S3. Кут SG90
задається числом `0…180` через UART або змінюється енкодером.

## Потік даних

```text
UART bytes → DecimalLineParser ─┐
                                ├→ EncoderUartServoController → Sg90
EC11 → IncrementalEncoder ──────┘
```

## Реалізація

- UART: `115200 8N1`, full duplex;
- команда: десятковий кут і Enter;
- encoder: `4 counts/detent`, `5°/detent`;
- servo: `0…180°`, `500…2400 µs`, `50 Hz`;
- ESP32-S3: Arduino `HardwareSerial` + LEDC;
- STM32F411: interrupt-driven USART2 + TIM4 + TIM2;
- heap allocation, blocking delay і busy-wait відсутні.

## Проєкт

Готовий shared PlatformIO firmware:
[`multiboard`](multiboard).
