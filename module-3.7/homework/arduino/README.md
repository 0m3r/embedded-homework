# ESP32-S3 Arduino — кодовий сейф

Arduino-framework реалізація Module 3.7 для
`freenove_esp32_s3_wroom`.

## Підключення

| Компонент | ESP32-S3 |
| --- | --- |
| EC11 CLK | `GPIO4` |
| EC11 DT | `GPIO5` |
| EC11 SW | `GPIO6` |
| SG90 signal | `GPIO16` |
| buzzer S через `100 Ω` | `GPIO17` |

EC11 та buzzer module живляться від `3.3 V`. SG90 живиться від
зовнішніх `5 V`; усі GND мають бути спільними.

## Build і monitor

```bash
pio run -e esp32s3
pio run -e esp32s3 -t upload
pio device monitor -b 115200
```

PIN: `4268`. Кнопка скидає введення і витрачає спробу.

## Перевірка

Build і hardware test пройдено: encoder, button, UART, SG90, buzzer,
wrong PIN та `ACCESS GRANTED`.
