# I²C scanner — STM32F411

Команда `i2c-scan` перевіряє дозволені 7-bit адреси `0x08–0x77`
і виводить пристрої, які відповіли `ACK`.

## Підключення

### OLED

| OLED | STM32F411 |
| --- | --- |
| `GND` | `GND` |
| `VDD` | `3.3V` |
| `SCK/SCL` | `PB6 / I2C1_SCL` |
| `SDA` | `PB7 / I2C1_SDA` |

OLED module містить pull-up резистори. Для іншого пристрою без
вбудованих pull-up потрібні приблизно `4.7 kΩ` від `SCL` і `SDA`
до `3.3 V`.

### USB–TTL

| USB–TTL | STM32F411 |
| --- | --- |
| `RX` | `PA2 / USART2_TX` |
| `TX` | `PA3 / USART2_RX` |
| `GND` | `GND` |

Adapter має використовувати `3.3 V` logic. Його `VCC` не підключається.
ST-Link використовується окремо для прошивки.

## Архітектура

```text
main
 └─ Stm32I2cApplication
     ├─ UartPort ────────────── IByteStream
     ├─ I2cPort ─────────────── II2cBus
     └─ I2cScannerController
```

- `Core/Communication/II2cBus` — portable асинхронний I²C interface;
- `Application/I2cScannerController` — parser і неблокуючий scanner;
- `Stm32/Hardware/I2cPort` — STM32 HAL I²C interrupt adapter;
- `Stm32/Hardware/UartPort` — interrupt-driven terminal adapter;
- `Stm32/I2c/Config.hpp` — піни, швидкості, buffers і scan range;
- `Stm32I2cApplication` — composition root і передавання `HAL_GetTick()`.

Scanner не очікує завершення probe у busy loop. I²C callbacks змінюють
стан adapter-а, а controller перевіряє його під час наступних `update()`.

## Build і upload

```bash
pio run -e stm32i2c
pio run -e stm32i2c -t upload
```

Terminal:

```bash
pio device monitor --port <UART_PORT> -b 115200 --echo
```

Команда й перевірений hardware result:

```text
i2c-scan
Scanning I2C bus (0x08-0x77)...
Found device at 0x3C
Done, 1 device(s) found
```

Фізично перевірено на STM32F411CE та OLED `0.96"` 128×64 з адресою
`0x3C`.

## Відмінності від teacher code

Поведінку збережено, але відповідальності розділено:

- немає application globals і `printf`;
- немає busy-wait під час I²C probe;
- ISR і HAL callbacks залишені у STM32 adapter-ах;
- portable controller залежить лише від `IByteStream` та `II2cBus`;
- hardware settings зібрані у `Config.hpp`.
