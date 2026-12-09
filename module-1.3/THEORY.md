# Теорія — ESP32-S3, PlatformIO та Blink

## 1. Що таке мікроконтролер

Мікроконтролер поєднує на одному кристалі:

- CPU;
- RAM;
- non-volatile flash interface;
- GPIO;
- timers;
- ADC;
- UART, SPI, I²C та іншу периферію.

Він виконує firmware, яке керує конкретним пристроєм.

Мікроконтролер відрізняється від single-board computer:

| MCU | SBC |
| --- | --- |
| запускає firmware | зазвичай запускає ОС |
| мале споживання | більше споживання |
| передбачуваний доступ до GPIO | доступ через драйвери ОС |
| обмежені RAM/flash | значно більше пам’яті |
| швидкий старт | довше завантаження |

ESP32-S3 із Arduino framework не є повністю bare-metal: framework
працює поверх ESP-IDF і FreeRTOS. Проте application code може лишатися
простим і схожим на класичний superloop.

## 2. ESP32-S3

ESP32-S3 — 32-бітний мікроконтролер Espressif із:

- двома Xtensa LX7 cores;
- Wi-Fi `2.4 GHz`;
- Bluetooth Low Energy;
- hardware timers і PWM LEDC;
- ADC;
- UART, SPI, I²C, I²S;
- USB OTG та USB Serial/JTAG на підтримуваних платах;
- зовнішньою flash і, залежно від модуля, PSRAM.

Точний обсяг flash/PSRAM визначається модулем:

```text
N8R8  → зазвичай 8 MB flash + 8 MB PSRAM
N16R8 → зазвичай 16 MB flash + 8 MB PSRAM
```

Не можна переносити pinout між різними dev boards без перевірки.

ESP32-S3 не підтримує Bluetooth Classic; для нього використовується
BLE.

## 3. Dev board

Development board додає до модуля:

- USB connector;
- voltage regulator;
- кнопки `BOOT` і `RESET`;
- pin headers;
- USB-UART bridge або native USB wiring;
- іноді power LED та user/RGB LED.

USB має три ролі:

1. живлення;
2. firmware upload;
3. serial monitor/debug.

Кабель повинен підтримувати data, а не лише charging.

## 4. Напруга та GPIO

ESP32-S3 працює з логічним рівнем приблизно `3.3 V`.

```text
LOW  ≈ 0 V
HIGH ≈ 3.3 V
```

GPIO не є джерелом живлення для потужного навантаження.

Не можна:

- подавати `5 V` на звичайний GPIO;
- підключати LED без резистора;
- живити мотор або реле без driver;
- перевищувати current limits із datasheet;
- використовувати pin без перевірки його boot/USB/flash функції.

Для зовнішнього LED:

```text
GPIO15 ── resistor ── LED ── GND
```

Резистор `220–330 Ω` підходить для багатьох навчальних LED, але точний
струм визначається формулою:

```text
I = (3.3 V − Vf) / R
```

## 5. Середовище розробки

PlatformIO працює як build system та project manager. VS Code є
редактором і frontend.

Типова структура:

```text
project/
├── platformio.ini
├── include/
├── lib/
├── src/
│   └── main.cpp
└── test/
```

Мінімальний `platformio.ini`:

```ini
[env:freenove_esp32_s3_wroom]
platform = espressif32
board = freenove_esp32_s3_wroom
framework = arduino
monitor_speed = 115200
```

Назву board потрібно звірити з реальною платою. Неправильний профіль
може задати хибний розмір flash, pin mapping або upload protocol.

## 6. Build pipeline

Кнопка Build запускає кілька етапів:

```text
source
  ↓ preprocessor
translation units
  ↓ compiler
object files
  ↓ linker
ELF
  ↓ image tools
BIN
```

### Preprocessing

Обробляються:

- `#include`;
- `#define`;
- conditional compilation.

### Compilation

C/C++ перетворюється в машинний код окремих object files.

### Linking

Linker поєднує application, framework і libraries, розміщує sections у
пам’яті та створює ELF.

### Binary image

Upload tool формує й записує flash images: bootloader, partition table
та application firmware.

## 7. Firmware upload

Типовий процес:

1. плата входить у download/bootloader mode;
2. host встановлює serial/USB connection;
3. flash sectors стираються;
4. binary записується;
5. checksum/hash перевіряється;
6. MCU reset;
7. запускається нове firmware.

Програма зберігається у flash після від’єднання комп’ютера.

### BOOT і RESET

На деяких платах auto-reset працює автоматично. Якщо upload не
починається:

1. затиснути `BOOT`;
2. коротко натиснути `RESET`;
3. запустити upload;
4. відпустити `BOOT` після початку connection.

Конкретна процедура залежить від плати.

## 8. Arduino framework

Application має дві знайомі функції:

```cpp
void setup();
void loop();
```

`setup()` викликається один раз після старту framework.

`loop()` викликається повторно. Усередині framework це не буквальний
bare-metal `while (true)`, а керований Arduino/FreeRTOS runtime.

## 9. GPIO API

### pinMode

```cpp
pinMode(pin, OUTPUT);
```

Налаштовує GPIO як digital output.

### digitalWrite

```cpp
digitalWrite(pin, HIGH);
digitalWrite(pin, LOW);
```

Встановлює логічний рівень.

`HIGH` означає логічну одиницю, а не гарантовано точні `3.300 V`.
Реальна напруга залежить від живлення та струму навантаження.

## 10. Blink

Мінімальний приклад:

```cpp
#include <Arduino.h>

namespace {
constexpr int LedPin = 15;
}

void setup()
{
    pinMode(LedPin, OUTPUT);
}

void loop()
{
    digitalWrite(LedPin, HIGH);
    delay(1'000);

    digitalWrite(LedPin, LOW);
    delay(1'000);
}
```

Послідовність:

```text
HIGH → 1 s → LOW → 1 s → repeat
```

Повний період:

```text
T = 1 s + 1 s = 2 s
f = 1 / T = 0.5 Hz
```

## 11. Чому delay допустимий лише на старті

`delay()` блокує поточний application flow. Під час затримки код не
може негайно:

- обробити кнопку;
- оновити інший LED;
- прочитати sensor;
- виконати application state machine.

Для першого Blink це просто й наочно. У реальному firmware
використовують неблокуюче планування.

## 12. Неблокуючий Blink

```cpp
#include <Arduino.h>

namespace {
constexpr int LedPin = 15;
constexpr std::uint32_t TogglePeriodMs = 1'000;

std::uint32_t lastToggleMs = 0;
bool ledOn = false;
}

void setup()
{
    pinMode(LedPin, OUTPUT);
}

void loop()
{
    const auto now = millis();
    if (now - lastToggleMs < TogglePeriodMs) {
        return;
    }

    lastToggleMs += TogglePeriodMs;
    ledOn = !ledOn;
    digitalWrite(LedPin, ledOn ? HIGH : LOW);
}
```

Віднімання unsigned time:

```text
now − previous
```

коректно працює через wraparound лічильника за умови, що інтервал
суттєво менший за половину його діапазону.

## 13. Serial Monitor

Serial допомагає бачити стан firmware:

```cpp
void setup()
{
    Serial.begin(115200);
    Serial.println("Blink started");
}
```

PlatformIO:

```bash
pio device list
pio device monitor -b 115200
```

Baud rate monitor має збігатися з `Serial.begin()`.

Native USB і USB-UART можуть з’являтися як різні device ports.

## 14. Команди PlatformIO

```bash
pio run
pio run -t upload
pio device list
pio device monitor -b 115200
pio run -t clean
```

Явний порт:

```bash
pio run -t upload --upload-port /dev/ttyACM1
```

Назва порту змінюється між ОС та підключеннями. Не слід копіювати її
без перевірки.

## 15. Типові помилки

### Плата не з’являється

- charging-only USB cable;
- несправний порт;
- відсутній driver USB-UART bridge;
- плата не живиться;
- використовується не той USB connector.

### Upload не підключається

- неправильний serial port;
- port зайнятий monitor;
- неправильний board profile;
- потрібен ручний BOOT mode;
- нестабільний USB cable.

### LED не блимає

- неправильний GPIO;
- LED розвернутий;
- немає GND;
- резистор або LED стоїть в одній breadboard group;
- onboard LED є active-low або addressable;
- firmware не завантажилося.

### Compile error

- файл не в `src/`;
- відсутній `#include <Arduino.h>`;
- помилка синтаксису;
- неправильно вказано framework;
- використовується API іншої версії core.

## 16. Терміни

**MCU** — мікроконтролер із CPU, пам’яттю та периферією.

**Firmware** — програма, що виконується embedded-пристроєм.

**Bootloader** — код, який запускає application або приймає нове
firmware.

**Compilation** — перетворення source code в object code.

**Linking** — об’єднання object files і libraries.

**Flashing** — запис binary image у non-volatile memory.

**GPIO** — general-purpose digital input/output.

**IDE** — інтегроване середовище розробки.

**Framework** — програмний шар із startup, API та libraries.

## 17. Відео

### ESP32: легкий старт

[![ESP32: легкий старт](https://img.youtube.com/vi/QuAkYkwP_SQ/hqdefault.jpg)](https://www.youtube.com/watch?v=QuAkYkwP_SQ)

### ESP32: основи програмування

[![ESP32: основи програмування](https://img.youtube.com/vi/bosxEIw5hbk/hqdefault.jpg)](https://www.youtube.com/watch?v=bosxEIw5hbk)

### VS Code + PlatformIO

[![VS Code + PlatformIO](https://img.youtube.com/vi/x8AnBOcyOFg/hqdefault.jpg)](https://www.youtube.com/watch?v=x8AnBOcyOFg)

## 18. Додаткові матеріали

- [Arduino: програмування](https://informatik.pp.ua/pidruchniki/programuvannya/arduino-prohramuvannia/)
- [Arduino GPIO](https://itmaster.biz.ua/electronics/arduino/arduino-gpio.html)
- [ESP32 GPIO](https://itmaster.biz.ua/electronics/esp32/esp32-gpio.html)
- [ESP32 Arduino](https://itmaster.biz.ua/electronics/esp32/esp32-arduino.html)
- [Налаштування PlatformIO](https://docs.lilka.dev/uk/latest/programming/environment/)
- [Embedded-інструменти](https://dou.ua/forums/topic/51237/)
