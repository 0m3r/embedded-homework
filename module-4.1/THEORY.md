# Теорія — UART

## 1. Що таке UART

UART (`Universal Asynchronous Receiver/Transmitter`) — апаратний блок,
який перетворює байти на послідовний потік бітів і виконує зворотне
перетворення.

```text
CPU byte → UART TX → біти на дроті
CPU byte ← UART RX ← біти на дроті
```

UART описує логіку передавання, але не задає фізичний стандарт кабелю.
GPIO-рівні `3.3 V`, RS-232 і RS-485 потребують різних електричних
інтерфейсів.

## 2. Асинхронна передача

Окремої лінії clock немає. Передавач і приймач заздалегідь погоджують:

- baud rate;
- кількість data bits;
- parity;
- кількість stop bits.

У стані спокою лінія має рівень `1`. Падіння до `0` означає початок
кадру. Приймач використовує цей фронт для синхронізації та вибирає біти
поблизу їх середини.

## 3. Кадр 8N1

Найпоширеніший формат — `8N1`:

```text
8 — вісім data bits
N — parity відсутня
1 — один stop bit
```

Один байт займає десять бітових інтервалів:

```text
idle  start  D0 D1 D2 D3 D4 D5 D6 D7  stop  idle
  1     0     ← data, молодший біт перший →   1     1
```

![UART frame 8N1](docs/uart-frame.svg)

Data bits передаються від `LSB` до `MSB`. Наприклад, `0x41` (`'A'`) має
двійковий вигляд `01000001`, але на лінії data bits з’являться в порядку:

```text
1 0 0 0 0 0 1 0
```

## 4. Baud rate

Baud rate задає кількість символів лінії за секунду. Для UART один
символ лінії кодує один біт, тому baud приблизно дорівнює bit/s.

Для `115200 8N1` корисна швидкість:

```text
115200 bit/s ÷ 10 bit/byte = 11520 byte/s
```

Час одного біта:

```text
Tbit = 1 / 115200 ≈ 8.68 µs
```

Час одного кадру:

```text
Tframe = 10 × Tbit ≈ 86.8 µs
```

Clock передавача й приймача не ідеальні. Якщо сумарна похибка завелика,
точка вибірки зміщується до межі біта, що спричиняє framing errors.

## 5. TX, RX і full duplex

Звичайний UART має незалежні лінії:

```text
Device A TX ─────────> Device B RX
Device A RX <───────── Device B TX
Device A GND ───────── Device B GND
```

Передача й приймання можуть відбуватися одночасно — це `full duplex`.
Для одностороннього логування достатньо `TX + GND`. Для echo потрібні
обидві лінії.

TX і RX підключаються навхрест. `TX–TX` або `RX–RX` не утворюють канал.

## 6. UART і USART

UART підтримує асинхронний режим. USART
(`Universal Synchronous/Asynchronous Receiver/Transmitter`) додатково
може працювати синхронно з clock line.

На STM32 периферія називається `USART`, але в classwork використовується
її асинхронний UART-режим.

## 7. Parity і stop bits

Parity додає просту перевірку:

- `even` — загальна кількість одиниць має бути парною;
- `odd` — загальна кількість одиниць має бути непарною;
- `none` — parity bit відсутній.

Parity знаходить частину одиничних помилок, але не виправляє їх і не
замінює CRC. Stop bits дають приймачу час завершити кадр та перевірити,
що лінія повернулася до `1`.

Типові формати:

| Формат | Data | Parity | Stop |
| --- | ---: | --- | ---: |
| `8N1` | 8 | none | 1 |
| `8E1` | 8 | even | 1 |
| `8O1` | 8 | odd | 1 |
| `7E1` | 7 | even | 1 |

Обидві сторони мають використовувати однаковий формат.

## 8. Способи роботи з UART

### 8.1. Polling

CPU очікує готовності peripheral:

```cpp
HAL_UART_Receive(&uart, &byte, 1, timeout);
```

Перевага — простота. Недолік — CPU блокується або постійно перевіряє
flags. Polling придатний для коротких навчальних тестів, але погано
масштабується.

### 8.2. Interrupts

UART створює interrupt, коли:

- прийнято байт;
- data register готовий до передачі;
- передавання завершено;
- виникла помилка.

ISR має швидко перемістити байт у/з буфера і завершитися. Розбір команд,
форматування тексту та інша довга робота виконуються в main loop.

### 8.3. DMA

DMA переносить блоки між UART і RAM без interrupt на кожний байт. Це
корисно для великих пакетів або високої швидкості.

Для потокового RX часто застосовують:

```text
UART RX → DMA circular buffer → IDLE-line event → parser
```

## 9. Кільцевий буфер

Interrupt може прийти в будь-який момент. Кільцевий буфер розділяє
швидкий peripheral і повільнішу application:

```text
UART RX ISR → [ ring buffer ] → application
application → [ ring buffer ] → UART TX ISR
```

`head` вказує, куди записувати, `tail` — звідки читати. Після кінця
масиву індекс переходить на початок.

Буфер не збільшує швидкість UART. Він лише поглинає короткі burst.
Якщо application довго не читає дані, буфер переповниться.

## 10. Помилки UART

| Помилка | Причина |
| --- | --- |
| `ORE` overrun | новий байт прийшов до читання попереднього |
| `FE` framing | stop bit не прочитано як `1` |
| `PE` parity | parity не збігається |
| `NE` noise | peripheral виявив нестабільний рівень |

Типові причини:

- різні baud rate або frame settings;
- відсутня спільна GND;
- TX/RX не перехрещені;
- рівні `5 V` подано на GPIO, який не є 5 V tolerant;
- довгі дроти, завади або погане живлення;
- application не встигає забирати RX data.

## 11. Текстовий і бінарний протокол

UART передає лише байти. Значення цих байтів визначає протокол.

Текстовий приклад:

```text
LED ON\r\n
```

Переваги: легко читати в terminal. Недоліки: більше байтів і потрібен
parser.

Бінарний пакет може мати:

```text
SOF | TYPE | LENGTH | PAYLOAD | CRC
```

Переваги: компактність і однозначний формат. Недоліки: складніше
перевіряти вручну.

UART не визначає межі повідомлень. Їх задає application protocol:
newline, фіксована довжина, length field або спеціальний delimiter.

## 12. CR і LF

Рядок може завершуватися:

- `LF` — `\n`, Linux;
- `CRLF` — `\r\n`, Windows і багато serial terminals;
- `CR` — `\r`, старі системи.

Parser має явно визначити прийнятний line ending. Інакше команда може
містити зайвий `\r` або оброблятися двічі.

## 13. USB–UART adapter

USB–UART bridge перетворює USB computer на UART logic signals.

```text
STM32 PA2 / USART2_TX → adapter RX
STM32 PA3 / USART2_RX ← adapter TX
STM32 GND             ↔ adapter GND
```

Використовується adapter із логічними рівнями `3.3 V`. Класичний RS-232
може мати додатні й від’ємні напруги та не підключається прямо до GPIO.

Не треба з’єднувати `VCC` adapter із платою, якщо STM32 вже живиться від
ST-Link, USB або іншого джерела.

## 14. Діагностика logic analyzer

Logic analyzer дозволяє перевірити:

- idle level;
- baud rate;
- start/data/stop bits;
- порядок `LSB first`;
- фактичні байти;
- паузи між кадрами.

Налаштування decoder мають збігатися з firmware, наприклад:

```text
UART, 115200 baud, 8 data bits, no parity, 1 stop bit, LSB first
```

## 15. Classwork

STM32F411 використовує `USART2`:

```text
PA2 → USART2_TX
PA3 → USART2_RX
115200 8N1
```

ESP32-S3 використовує Arduino `HardwareSerial`:

```text
GPIO9  → UART1 TX
GPIO10 → UART1 RX
```

На обох платформах UART приймає десятковий кут до Enter:

```text
"120\r\n" → DecimalLineParser → 120° → Sg90
```

Encoder лишається другим джерелом команди й змінює поточний кут на
`5°` за detent. Shared controller не залежить від Arduino або STM32 HAL.

Classwork підтверджує одночасно:

- правильне підключення TX/RX;
- спільну GND;
- однаковий baud rate і frame format;
- роботу приймання, parser і передачі;
- керування SG90 через UART та encoder.

## 16. Відео

### UART на ESP32 українською

[![UART на ESP32: основи серійного зв'язку](https://img.youtube.com/vi/BmplzMwIIQU/hqdefault.jpg)](https://www.youtube.com/watch?v=BmplzMwIIQU)

Україномовний вступ до UART та практичної серійної комунікації на
ESP32.

### UART: кадр, синхронізація та timing

[![Understanding UART](https://img.youtube.com/vi/sTHckUyxwp8/hqdefault.jpg)](https://www.youtube.com/watch?v=sTHckUyxwp8)

Коротке наочне пояснення start bit, data bits, parity, stop bit і
вибірки сигналу приймачем.

### UART, I²C і SPI

[![Serial Communications Explained: UART, I2C and SPI](https://img.youtube.com/vi/IyGwvGzrqp8/hqdefault.jpg)](https://www.youtube.com/watch?v=IyGwvGzrqp8)

Порівняння трьох базових послідовних інтерфейсів. Частина про UART
починається приблизно з `3:14`.

### UART driver: polling, interrupts і ring buffer

[![Write a UART driver](https://img.youtube.com/vi/wC9a0IkPA1A/hqdefault.jpg)](https://www.youtube.com/watch?v=wC9a0IkPA1A)

Практична реалізація UART driver: від blocking polling до interrupts і
кільцевого буфера.

### UART через logic analyzer

[![Decoding UART, I2C and a non-standard signal](https://img.youtube.com/vi/jocVpFqlpOo/hqdefault.jpg)](https://www.youtube.com/watch?v=jocVpFqlpOo)

Захоплення реальних сигналів і декодування UART за допомогою logic
analyzer.
