# Homework — мініпроєкт «Кодовий сейф»

## Сценарій

1. Обертання енкодера збільшує поточну цифру циклічно `0…9`.
2. Зміна напрямку підтверджує цифру.
3. Перший tick у новому напрямку лише підтверджує попередню цифру.
4. Натискання кнопки скидає введення та витрачає одну спробу.
5. Правильний PIN `4268` відкриває SG90 і програє success signal.
6. Неправильний PIN витрачає одну з трьох спроб.
7. Після третьої невдалої спроби сейф блокується до reset MCU та
   програє alarm signal.

## Архітектура

```text
TIM4 encoder ─→ IncrementalEncoder ─┐
                                    ├→ SafeController
PB8 button ───→ DebouncedButton ────┘        │
                                             ├→ UART log
                                             ├→ SG90 lock
                                             └→ buzzer signals
```

`SafeController` — platform-independent state machine. Він не залежить від
HAL, GPIO, servo чи buzzer. STM32 та майбутній ESP-IDF варіант надають лише
hardware adapters.

## Реалізації

- [`stm32`](stm32) — STM32F411, TIM4 encoder, TIM2 servo, TIM3 buzzer;
- ESP32-S3 ESP-IDF — заплановано після перевірки STM32 на hardware.
