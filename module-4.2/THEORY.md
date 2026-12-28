# Теорія — I²C / TWI

## 1. Що таке I²C

I²C (`Inter-Integrated Circuit`) — синхронний послідовний інтерфейс,
створений для зв'язку мікросхем на одній платі або на короткій відстані.
Для обміну використано дві спільні сигнальні лінії:

```text
SDA — Serial Data
SCL — Serial Clock
```

Один controller може працювати з багатьма target devices:

```text
controller ─┬─ temperature sensor
            ├─ OLED display
            ├─ EEPROM
            └─ RTC
```

![I²C bus](docs/i2c-bus.svg)

Кожний target має адресу. Тому кільком пристроям достатньо тих самих
`SDA`, `SCL` і спільної `GND`.

## 2. I²C і TWI

Назва I²C належить NXP. Назва TWI (`Two-Wire Interface`) історично
використовувалася Atmel для сумісного двопровідного peripheral.

У більшості навчальних проєктів:

```text
I²C ≈ I2C ≈ TWI
```

Конкретні peripheral можуть мати відмінності, тому остаточним джерелом
залишається datasheet мікроконтролера або сенсора.

## 3. Controller і target

Сучасна термінологія:

- `controller` починає транзакцію та зазвичай генерує clock;
- `target` відповідає на свою адресу;
- `transmitter` передає поточний байт;
- `receiver` приймає поточний байт.

У старих datasheets використовуються терміни `master` і `slave`. Вони
означають відповідно `controller` і `target`.

Напрямок може змінюватися всередині однієї операції. Наприклад,
controller спочатку передає номер регістра, а потім target передає
значення цього регістра.

## 4. Синхронна передача

На відміну від UART, I²C має окрему clock line `SCL`. Дані на `SDA`
зазвичай змінюються, коли `SCL` має низький рівень, і зчитуються, коли
`SCL` високий.

```text
SCL: __/‾‾\__/‾‾\__/‾‾\__/‾‾\__
SDA: --D7----D6----D5----D4-----
```

Під час високого `SCL` значення `SDA` має бути стабільним. Винятки —
спеціальні умови `START` і `STOP`.

I²C передає біти від `MSB` до `LSB`, тобто старший біт першим. Це
відрізняється від типового UART, де data bits ідуть `LSB first`.

## 5. Open-drain і pull-up резистори

Виходи I²C працюють як `open-drain`:

- пристрій може активно притягнути лінію до `GND`;
- пристрій не формує високий рівень;
- високий рівень створює pull-up резистор.

```text
3.3 V ── Rpull-up ── SDA ── open-drain outputs
3.3 V ── Rpull-up ── SCL ── open-drain outputs
```

Тому I²C потребує два pull-up резистори — окремо для `SDA` і `SCL`.
Типове початкове значення для короткої 3.3 V bus:

```text
4.7 kΩ
```

Але правильне значення залежить від:

- напруги bus;
- швидкості;
- сумарної ємності доріжок, проводів і входів;
- допустимого струму open-drain output;
- вимог до rise time.

Занадто великий опір дає повільний фронт `LOW → HIGH`. Занадто малий
створює надмірний струм, коли лінія притягнута до `GND`.

## 6. Навіщо потрібен open-drain

Кілька пристроїв підключені до одних ліній. Якби один push-pull output
формував `HIGH`, а інший одночасно `LOW`, виник би майже короткий шлях
між живленням і землею.

Open-drain утворює логічне `wired-AND`:

```text
усі відпустили лінію → HIGH
хоча б один тримає LOW → LOW
```

Це дозволяє безпечно реалізувати:

- `ACK`;
- clock stretching;
- multi-controller arbitration;
- спільну bus для багатьох target devices.

## 7. Розрахунок pull-up

Нижню межу опору обмежує максимальний струм, який пристрій може
поглинути:

```text
Rp(min) = (VDD - VOL(max)) / IOL
```

Верхню межу обмежує допустимий rise time:

```text
Rp(max) ≈ tr(max) / (0.8473 × Cbus)
```

де `Cbus` — сумарна ємність bus.

Для `3.3 V` і `4.7 kΩ` струм під час низького рівня приблизно:

```text
I ≈ 3.3 V / 4.7 kΩ ≈ 0.7 mA
```

Багато breakout modules уже містять pull-up резистори. Коли модулі
підключені паралельно, їх опори також паралельні:

```text
4.7 kΩ || 4.7 kΩ ≈ 2.35 kΩ
```

Тому перед додаванням власних резисторів треба перевірити схеми модулів.

## 8. START і STOP

У стані спокою обидві лінії високі.

`START`:

```text
SDA: HIGH → LOW, поки SCL = HIGH
```

`STOP`:

```text
SDA: LOW → HIGH, поки SCL = HIGH
```

START повідомляє всім devices про початок транзакції. STOP звільняє
bus.

`Repeated START` починає наступну фазу без проміжного STOP. Він потрібен,
наприклад, щоб після запису номера регістра одразу перейти до читання,
не віддаючи bus іншому controller.

## 9. Адресація

Найчастіше використовується 7-bit address. Після START controller
передає:

```text
A6 A5 A4 A3 A2 A1 A0 R/W
```

Восьмий біт задає напрямок:

```text
R/W = 0 → controller пише target
R/W = 1 → controller читає target
```

Наприклад, для 7-bit address `0x3C`:

```text
write address byte = (0x3C << 1) | 0 = 0x78
read address byte  = (0x3C << 1) | 1 = 0x79
```

Більшість сучасних libraries очікує саме 7-bit value `0x3C`, а зсув і
`R/W` додає driver. Передавання `0x78` замість `0x3C` — типова помилка.

Існує також 10-bit addressing, але в навчальних сенсорах воно
зустрічається рідко.

## 10. ACK і NACK

Після кожних восьми бітів передавач відпускає `SDA`, а приймач формує
дев'ятий clock:

```text
SDA = LOW  → ACK, байт прийнято
SDA = HIGH → NACK, підтвердження немає
```

Після address byte:

- `ACK` означає, що target із такою адресою відповів;
- `NACK` може означати неправильну адресу, відсутнє живлення, погане
  підключення або зайнятий device.

Під час читання controller підтверджує всі потрібні байти через ACK.
Останній байт він завершує NACK, щоб target припинив передачу.

![I²C frame: START, address, data, ACK і STOP](docs/i2c-frame.svg)

На діаграмі перший frame містить 7-bit address, напрямок `R/W` і
дев'ятий clock для `ACK`. Наступний frame передає вісім data bits від
`D7` до `D0`, після чого йдуть `ACK` та `STOP`.

## 11. Запис у target

Типовий запис значення `0x55` у register `0x10` target `0x3C`:

```text
START
ADDRESS 0x3C + WRITE → ACK
REGISTER 0x10        → ACK
DATA 0x55            → ACK
STOP
```

У компактному вигляді:

```text
S | 0x3C W | ACK | 0x10 | ACK | 0x55 | ACK | P
```

Точний формат визначає datasheet target. Деякі devices очікують
16-bit register address або кілька data bytes.

## 12. Читання регістра

Типове читання register `0x10`:

```text
START
ADDRESS 0x3C + WRITE → ACK
REGISTER 0x10        → ACK
REPEATED START
ADDRESS 0x3C + READ  → ACK
DATA from target     → NACK
STOP
```

Скорочено:

```text
S | 0x3C W | A | 0x10 | A | Sr | 0x3C R | A | DATA | N | P
```

Позначення:

- `S` — START;
- `Sr` — repeated START;
- `A` — ACK;
- `N` — NACK;
- `P` — STOP.

## 13. Швидкісні режими

Основні режими I²C:

| Режим | Частота SCL |
| --- | ---: |
| Standard-mode | до `100 kHz` |
| Fast-mode | до `400 kHz` |
| Fast-mode Plus | до `1 MHz` |
| High-speed mode | до `3.4 MHz` |

Усі devices на bus повинні підтримувати вибрану швидкість. Breadboard,
довгі jumper wires і велика кількість modules збільшують ємність, тому
для першого запуску краще використовувати `100 kHz`.

Частота `SCL` не дорівнює корисній швидкості data. На кожний байт
потрібно дев'ять clock pulses: вісім data bits і ACK/NACK. Додатково є
address, START/STOP та register bytes.

## 14. Clock stretching

Target може утримувати `SCL` у LOW, якщо йому потрібен додатковий час.
Controller має дочекатися фактичного HIGH.

```text
controller відпустив SCL
target продовжує тримати LOW
target готовий і відпускає SCL
pull-up піднімає SCL до HIGH
```

Це називається `clock stretching`. Не всі controller implementations
однаково добре його підтримують, тому потрібні datasheet і timeout.

## 15. Arbitration

I²C може підтримувати кілька controllers. Кожен transmitter одночасно
передає та читає `SDA`.

Якщо controller намагався передати `1`, але прочитав `0`, інший
controller має пріоритет. Перший припиняє передачу:

```text
відправив HIGH, прочитав LOW → arbitration lost
```

Завдяки open-drain конфлікт не пошкоджує outputs. У звичайному
навчальному проєкті використовується один controller.

## 16. Конфлікт адрес

На одній bus не можуть нормально працювати два однакові targets з
однаковою адресою, якщо обидва відповідають одночасно.

Варіанти вирішення:

- змінити address pins `A0/A1/A2`;
- змінити адресу через configuration register;
- використати інший I²C peripheral;
- використати I²C multiplexer, наприклад `TCA9548A`;
- керувати живленням або enable pins окремо.

I²C scanner показує адреси, які відповіли ACK, але не визначає модель
device і не гарантує, що register protocol правильний.

## 17. Логічні рівні

Рівень HIGH визначається напругою, до якої підключені pull-ups. Якщо
pull-ups модуля йдуть до `5 V`, на `SDA/SCL` може з'явитися `5 V`.

Для ESP32-S3 потрібна 3.3 V bus. Не можна покладатися на те, що його
GPIO витримає `5 V`.

Для devices із різними напругами застосовується bidirectional
open-drain level shifter, часто на двох MOSFET. Звичайний односторонній
резистивний дільник незручний, бо `SDA` передає дані в обох напрямках.

## 18. Polling, interrupts і DMA

### Polling

Програма запускає транзакцію та очікує завершення. Просто, але може
блокувати control loop.

### Interrupts

Peripheral повідомляє про події:

- address transmitted;
- byte transmitted або received;
- ACK failure;
- arbitration lost;
- bus error;
- STOP detected.

Application не повинна виконувати довгу роботу в ISR.

### DMA

DMA корисний для більших блоків data, наприклад framebuffer display.
START, address, repeated START і STOP усе одно координує I²C peripheral
та driver.

## 19. Типові помилки

| Симптом | Можлива причина |
| --- | --- |
| Scanner не бачить device | немає GND, неправильна адреса, SDA/SCL переплутані |
| Обидві лінії LOW | short circuit або device утримує bus |
| Лінії HIGH, але немає ACK | target не живиться, неправильна адреса чи рівні |
| Працює на 100 kHz, не працює на 400 kHz | слабкі pull-ups або велика Cbus |
| Значення неправильні | помилковий register map, byte order або scaling |
| Bus зависає після reset | controller reset під час незавершеної транзакції |
| Два modules працюють окремо, але не разом | конфлікт адрес або забагато pull-ups |

Також треба перевірити, чи address у datasheet подано як 7-bit value,
чи як уже зсунуті 8-bit write/read bytes.

## 20. Відновлення завислої bus

Target може залишити `SDA` у LOW, якщо controller перезавантажився
посеред читання.

Типова recovery procedure:

1. Перевести `SCL` у open-drain GPIO.
2. Сформувати до дев'яти clock pulses.
3. Перевіряти, чи target відпустив `SDA`.
4. Сформувати STOP.
5. Повторно ініціалізувати I²C peripheral.

Recovery не замінює timeout і правильну обробку errors. Якщо line LOW
через hardware short, pulses не допоможуть.

## 21. Діагностика logic analyzer

Logic analyzer підключається:

```text
analyzer GND → common GND
channel 0    → SDA
channel 1    → SCL
```

Decoder має знати, яка channel є `SDA`, а яка `SCL`. Baud rate вручну
задавати не потрібно: clock присутній на `SCL`.

На capture перевіряють:

- START і STOP;
- 7-bit address;
- напрямок read/write;
- ACK/NACK;
- register і data bytes;
- repeated START;
- фактичну частоту SCL;
- clock stretching;
- rise time.

Осцилограф краще показує електричну форму фронтів, а logic analyzer —
логічний зміст транзакції.

## 22. I²C, UART і SPI

| Властивість | I²C | UART | SPI |
| --- | --- | --- | --- |
| Clock line | так | ні | так |
| Базові signal lines | 2 | 2 | 3 + CS |
| Addressing | так | ні | через CS |
| Duplex | half-duplex data | full-duplex | full-duplex |
| Pull-ups | обов'язкові | зазвичай ні | зазвичай ні |
| Кілька devices | на спільній bus | point-to-point | окремі CS |
| Типова швидкість | середня | середня | висока |

I²C зручний для багатьох повільних peripherals. SPI краще для високої
швидкості. UART зручний для point-to-point communication і terminal
diagnostics.

## 23. Практичний checklist

Перед запуском:

1. Перевірити pinout `SDA/SCL` і alternate function.
2. З'єднати спільну `GND`.
3. Перевірити напругу pull-ups.
4. Переконатися, що pull-ups існують і не надто малі.
5. Знайти 7-bit address у datasheet.
6. Почати зі `100 kHz`.
7. Запустити scanner.
8. Перевірити register map і byte order.
9. Додати timeout та error handling.
10. За потреби зняти capture logic analyzer.

## 24. Основні матеріали

### Офіційна документація ESP-IDF

[I²C Driver — ESP-IDF Programming Guide](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/i2c.html)

Документація описує сучасну bus-device architecture ESP-IDF:
створення controller bus, додавання targets за адресами, `transmit()`,
`receive()`, `transmit_receive()`, `probe()` та custom operations із
явним керуванням `START`, `STOP` і `ACK/NACK`. Також розглянуто target
mode, asynchronous callbacks, power management та IRAM-safe ISR.

## 25. Відео

### Практичний I²C tutorial від GreatScott!

[![Electronic Basics #19: I2C and how to use it](https://img.youtube.com/vi/_fgWQ3TIhyE/hqdefault.jpg)](https://www.youtube.com/watch?v=_fgWQ3TIhyE)

Структура frame `START → address → R/W → ACK → data → STOP` і
практичне керування FM receiver `TEA5767` через Arduino `Wire`.
Приклад показує розрахунок PLL за datasheet, перетворення значення у
bytes, передавання п'яти control bytes і перевірку signals.

### Повний огляд I²C

[![Understanding I2C](https://img.youtube.com/vi/CAvawEcxoPU/hqdefault.jpg)](https://www.youtube.com/watch?v=CAvawEcxoPU)

Наочне пояснення topology, START/STOP, address, read/write, ACK/NACK,
pull-ups і швидкісних режимів.

### I²C з Arduino та сенсором

[![How I2C Communication Works](https://img.youtube.com/vi/6IAkYpmA1DQ/hqdefault.jpg)](https://www.youtube.com/watch?v=6IAkYpmA1DQ)

Принцип роботи протоколу та практичний приклад читання sensor через
Arduino.

### Advanced topics від Texas Instruments

[![Introduction to I2C: Advanced topics](https://img.youtube.com/vi/eUHgfQf0hHY/hqdefault.jpg)](https://www.youtube.com/watch?v=eUHgfQf0hHY)

Clock stretching, arbitration та інші деталі для глибшого розуміння
bus.

### I²C через logic analyzer

[![Deep dive into I2C protocol](https://img.youtube.com/vi/Esl6mkuhB-k/hqdefault.jpg)](https://www.youtube.com/watch?v=Esl6mkuhB-k)

Розбір реальних `SDA/SCL` signals, register writes і reads за допомогою
logic analyzer.
