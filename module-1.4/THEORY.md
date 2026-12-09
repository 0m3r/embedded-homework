# Теорія — GPIO, pinout і datasheet ESP32-S3

## GPIO

GPIO — програмно конфігурований контакт між MCU та зовнішньою схемою:

```text
INPUT  → зчитування рівня
OUTPUT → встановлення рівня
alternate function → UART, SPI, I²C, LEDC тощо
```

Кількість доступних контактів визначає не лише чип, а й module,
корпус, flash/PSRAM та dev board. Тому таблицю «безпечних GPIO» не можна
переносити між ESP32, ESP32-S3 та різними платами.

## Електричні рівні

ESP32-S3 використовує логіку `3.3 V` і не є 5V-tolerant.

`HIGH` і `LOW` — логічні діапазони, а не гарантовано точні `3.3 V` та
`0 V`. Порогові рівні, leakage і drive capability беруться з актуального
datasheet для потрібної supply voltage.

> Значення на кшталт `40 mA` — absolute maximum, не робоча рекомендація.
> Навантаження проєктують за DC characteristics і сумарними limits.

LED:

```text
GPIO ── 220–1000 Ω ── LED ── GND
I ≈ (3.3 V − Vf) / R
```

Мотори, реле та потужні LED керуються через transistor/MOSFET driver.

## Input і output

```cpp
pinMode(16, OUTPUT);
digitalWrite(16, HIGH);

pinMode(17, INPUT);
const auto state = digitalRead(17);
```

`INPUT` має високий impedance. Непідключений вхід floating і може
хаотично реагувати на шум.

## Pull-up і pull-down

```cpp
pinMode(17, INPUT_PULLUP);
pinMode(17, INPUT_PULLDOWN);
```

Типова active-low кнопка:

```text
внутрішній pull-up
       │
GPIO17 ├──── button ──── GND
```

```text
released → HIGH
pressed  → LOW
```

Внутрішні підтяжки слабкі та мають широкий tolerance. Для довгих ліній,
шумного середовища або точного timing використовують зовнішні резистори.

## IO_MUX і GPIO Matrix

`IO_MUX` вибирає GPIO або native peripheral function фізичного pad.
Native route може мати кращі high-speed characteristics.

`GPIO Matrix` гнучко маршрутизує багато цифрових peripheral signals.
Не всі сигнали й не всі pads взаємозамінні: analog, USB, memory та
частина high-speed functions мають окремі обмеження.

Точні speed limits треба брати з ESP32-S3 Technical Reference Manual,
а не переносити універсальне число з іншого ESP32.

## Strapping pins

Strapping pins зчитуються під час reset і впливають на boot
configuration. Для ESP32-S3 їх перелік і функції перевіряють у datasheet.

Практичні правила:

- не нав’язувати їм неправильний рівень під час reset;
- враховувати кнопки, LED і зовнішні pull resistors;
- GPIO0 часто пов’язаний із download mode;
- не використовувати GPIO45/46 без перевірки board schematic;
- після boot частина strapping pads може працювати як GPIO, якщо схема
  не заважає старту.

## Flash, PSRAM, USB і UART

Module variants використовують різні memory interfaces. Контакти,
зайняті flash/PSRAM усередині модуля, можуть бути недоступні, але
конкретний список залежить від module variant.

Окремо перевіряють:

- USB D−/D+;
- UART console TX/RX;
- JTAG;
- onboard RGB/user LED;
- pins, не виведені на headers.

Позначення YD-ESP32-S3, Freenove та generic DevKit не мають однакового
pinout. Board schematic має пріоритет над випадковою pinout-картинкою.

## ADC

ESP32-S3 має ADC channels на визначених analog-capable pads. Raw code:

```text
12 bit → nominally 0…4095
```

Але не можна точно рахувати:

```text
voltage = raw × 3.3 / 4095
```

без урахування attenuation, calibration, reference variation,
nonlinearity та source impedance. Для напруги використовується
калібрований API ESP-IDF або перевірене Arduino API.

Твердження про конфлікт ADC2 з Wi-Fi залежить від конкретного ESP32
target і версії driver. Його не слід автоматично переносити з
оригінального ESP32 на ESP32-S3.

Вхідна напруга ніколи не повинна виходити за electrical limits GPIO.

## Кнопка і debounce

Механічна кнопка створює кілька переходів протягом кількох мілісекунд.
Блокуючий `delay(50)` годиться лише для першої демонстрації.

Production-підхід:

```text
raw state changed
      ↓
запам’ятати час
      ↓
стан стабільний N ms
      ↓
підтвердити edge
```

Це дозволяє application обслуговувати інші події.

## Як читати datasheet

1. перевірити повну назву chip/module/board;
2. знайти pin definitions;
3. перевірити strapping pins;
4. прочитати absolute maximum ratings;
5. прочитати recommended conditions і DC characteristics;
6. перевірити peripheral pin tables;
7. звірити module datasheet із board schematic;
8. перевірити errata;
9. зафіксувати вибір пінів у схемі та коді.

`Absolute maximum` не є нормальним робочим режимом.

## Типові помилки

- `5 V` безпосередньо на GPIO;
- floating input;
- LED без резистора;
- важке навантаження від GPIO;
- використання strapping pin без аналізу boot;
- зайняття USB/UART pin;
- pinout від іншої ESP32 board;
- hardcoded «безпечний список» без schematic;
- blocking debounce;
- припущення, що raw ADC дорівнює точній напрузі.

## Відео

### Порти вводу/виводу ESP32

[![GPIO ESP32](https://img.youtube.com/vi/NEEoDz9JBFs/hqdefault.jpg)](https://www.youtube.com/watch?v=NEEoDz9JBFs)

### Pull-up і pull-down

[![Підтягувальний резистор](https://img.youtube.com/vi/HGct75UXhlA/hqdefault.jpg)](https://www.youtube.com/watch?v=HGct75UXhlA)

## Джерела

- [ESP32-S3-WROOM-1/1U Datasheet](https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.html)
- [PlatformIO Documentation](https://docs.platformio.org/)
- [ESP32 GPIO](https://itmaster.biz.ua/electronics/esp32/esp32-gpio.html)
- [Digital inputs/outputs](https://randomnerdtutorials.com/esp32-digital-inputs-outputs-arduino/)
