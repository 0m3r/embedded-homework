# UART керує SG90 — ESP32-S3 і STM32F411

Один shared controller приймає абсолютний кут `0…180` через UART або
змінює поточний кут енкодером EC11 по `5°` за detent.

## Потік даних

```text
UART "0…180 + Enter" → DecimalLineParser ─┐
                                          ├→ EncoderUartServoController
EC11 → IncrementalEncoder → ±5°/detent ───┘
                                          ↓
                                         Sg90
                                          ↓
                                 ESP32 LEDC / STM32 TIM2
```

## ESP32-S3 Arduino

| Сигнал | ESP32-S3 |
| --- | --- |
| EC11 CLK | `GPIO4` |
| EC11 DT | `GPIO5` |
| SG90 signal | `GPIO16` |
| UART1 TX | `GPIO9` → USB–UART RX |
| UART1 RX | `GPIO10` ← USB–UART TX |

ESP32 firmware перевірено фізично: UART commands `45`, `46`, `56`,
`120`, `122`, encoder і SG90 працюють.

## STM32F411

| Сигнал | STM32F411 |
| --- | --- |
| EC11 CLK | `PB6 / TIM4_CH1` |
| EC11 DT | `PB7 / TIM4_CH2` |
| EC11 SW | `PB8`, не використовується в classwork |
| SG90 signal | `PA1 / TIM2_CH2` |
| USART2 TX | `PA2` → USB–UART RX |
| USART2 RX | `PA3` ← USB–UART TX |

STM32 firmware перевірено фізично: encoder керує SG90, UART command
`45\r\n` повертає `angle= 45 deg`.

SG90 живиться від окремого стабілізованого `5 V`. Землі джерела, SG90,
плати й USB–UART adapter мають бути спільними. Adapter використовує
`3.3 V` logic; його `VCC` не підключається.

## Архітектура

- `Core/Communication/IByteStream` — platform-independent byte stream;
- `Core/Communication/DecimalLineParser` — десяткове число до Enter;
- `Core/Communication/ByteRingBuffer` — RX/TX buffers STM32;
- `Application/EncoderUartServoController` — shared use case;
- `Esp32/Hardware/ArduinoUartPort` — Arduino `HardwareSerial`;
- `Stm32/Hardware/UartPort` — USART2 interrupts без busy-wait;
- `Core/Hardware/Sg90` — angle-to-pulse conversion;
- `EncoderGpio` або `EncoderTimer` — platform encoder adapter.

Hardware UART сам формує кадри `115200 8N1`; окремий software
`UartFrame` class не потрібен. Application parser працює вже з готовими
байтами.

## Відмінності від teacher code

Teacher code містить peripherals, parser і use case в одному
`main.cpp`. Тут поведінка збережена, але відповідальності розділено:

- parser не працює всередині ISR;
- ISR тільки переміщує bytes;
- TX STM32 не має busy-wait на `HAL_UART_STATE_READY`;
- Core не містить Arduino або STM32 HAL headers;
- UART commands понад `180°` відхиляються явно;
- servo додатково clamp-ить будь-яку команду як останній рівень захисту.

## Build

```bash
pio run -e esp32uart
pio run -e stm32uart
```

## Upload

```bash
pio run -e esp32uart -t upload --upload-port <ESP_PORT>
pio run -e stm32uart -t upload
```

## Monitor

```bash
pio device monitor --port <UART_PORT> -b 115200 --echo
```

Приклад:

```text
45
angle= 45 deg
181
OUT OF RANGE: use 0..180
```
