# Модуль 4.2 — I²C

Модуль знайомить із синхронним двопровідним інтерфейсом I²C/TWI:
лініями `SDA/SCL`, адресацією пристроїв, умовами `START/STOP`,
підтвердженням `ACK/NACK`, читанням регістрів і електричними
особливостями open-drain bus.

## Матеріали

- [`THEORY.md`](THEORY.md) — протокол, адресація, pull-up резистори,
  timing, ESP-IDF reference, відео, типові транзакції та діагностика;
- [`docs/i2c-bus.svg`](docs/i2c-bus.svg) — топологія I²C bus;
- [`docs/i2c-frame.svg`](docs/i2c-frame.svg) — START, address/data
  frames, `R/W`, `ACK` і `STOP`;
- [`docs/ssd1306-init-flow.svg`](docs/ssd1306-init-flow.svg) — блок-схема
  ініціалізації OLED SSD1306;
- [`classwork`](classwork) — неблокуючий I²C scanner для STM32F411;
- [`homework`](homework) — план роботи з OLED SSD1306: команди, дані та
  порядок передачі.

Classwork фізично перевірено з OLED на адресі `0x3C`.
