# Теорія — інкрементальні енкодери, позиція та швидкість

## 1. Що вимірює енкодер

Енкодер перетворює механічне обертання на електричні сигнали. За цими
сигналами мікроконтролер може визначити:

- напрямок обертання;
- відносну позицію вала або колеса;
- кількість повних обертів;
- кут повороту;
- швидкість у `RPM` або рад/с.

Інкрементальний енкодер повідомляє не абсолютний кут, а **зміну**
положення. Після перезапуску значення лічильника невідоме відносно
механізму. Для абсолютної координати потрібна процедура homing за
кінцевим вимикачем, index-імпульс `Z` або абсолютний енкодер.

```text
обертання вала → імпульси A/B → декодування напрямку
             → signed count → кут, оберти, RPM
```

## 2. Типи енкодерів

### 2.1. Контактний механічний

Рухомі металеві контакти замикають виходи `A` і `B` на загальний контакт.
Такі енкодери дешеві та зручні для ручок меню, але мають:

- брязкіт контактів;
- обмежений механічний ресурс;
- невисоку допустиму швидкість;
- ризик хибних переходів без debounce.

Типові виходи можуть бути пасивними, тому потребують pull-up або
pull-down резисторів.

### 2.2. Оптичний

Диск із прозорими й непрозорими секторами перериває світловий потік між
LED та фотоприймачами. Переваги:

- немає механічного контакту сигналу;
- висока роздільна здатність і швидкість;
- стабільні фронти.

Недоліки: чутливість до пилу, складніша конструкція та постійне
споживання струму випромінювачем.

### 2.3. Магнітний

Магніт на валу змінює поле біля Hall-сенсорів або спеціальної мікросхеми.
Такий енкодер стійкий до пилу, вологи й зношування. Точність залежить від
положення магніту, повітряного зазору та зовнішніх магнітних полів.

| Тип | Контактний знос | Типова швидкість | Стійкість до бруду |
| --- | --- | --- | --- |
| Контактний | Є | Низька | Середня |
| Оптичний | Немає | Висока | Низька |
| Магнітний | Немає | Висока | Висока |

## 3. Квадратурні сигнали A і B

Квадратурний енкодер формує два цифрові сигнали однакової частоти,
зсунуті за фазою приблизно на `90°`. У кожний момент стан описується
двома бітами:

```text
state = AB
```

Для одного напрямку можлива послідовність:

```text
CW:  00 → 10 → 11 → 01 → 00
```

Для протилежного:

```text
CCW: 00 → 01 → 11 → 10 → 00
```

![Квадратурні сигнали A/B і послідовність станів](docs/quadrature-signals.svg)

Назви `CW` і `CCW` умовні: знак залежить від того, з якого боку
дивитися на вал і як підключені канали `A` та `B`. Щоб змінити знак,
можна поміняти `A/B` місцями або інвертувати результат у програмі.

Коректний сусідній перехід змінює лише один біт:

```text
00 ↔ 01 ↔ 11 ↔ 10 ↔ 00
```

Прямий перехід `00 → 11` або `01 → 10` змінює обидва біти. Він може
означати пропущений фронт, заваду або занадто повільне опитування.

## 4. Режими X1, X2 та X4

Нехай виробник указує `PPR` — кількість періодів каналу `A` за один
оберт. Кількість відліків залежить від способу декодування:

| Режим | Які події рахуються | Відліків за оберт |
| --- | --- | --- |
| X1 | Один фронт `A` | `PPR` |
| X2 | Обидва фронти `A` | `2 × PPR` |
| X4 | Обидва фронти `A` і `B` | `4 × PPR` |

Для X4:

```text
countsPerRevolution = PPR × 4
```

Термінологія datasheet не завжди однакова. `PPR`, `CPR`, pulses,
cycles і counts можуть означати різні величини. Перед розрахунками
потрібно перевірити, чи число вже враховує X4.

Вища кратність дає кращу кутову роздільну здатність:

```text
degreesPerCount = 360° / countsPerRevolution
angleDegrees = count × 360° / countsPerRevolution
revolutions = count / countsPerRevolution
```

Але X4 створює вчетверо більше подій, ніж X1, тому збільшує вимоги до
частоти опитування, ISR або апаратного лічильника.

## 5. Визначення напрямку

### 5.1. Перевірка рівня другого каналу

На фронті `A` читають рівень `B`. Від того, випереджає чи відстає `B`,
визначають знак кроку. Це простий спосіб X1/X2, але він використовує не
всі переходи й гірше виявляє помилки.

Псевдокод для одного фронту:

```cpp
onEdgeA() {
    count += readB() ? -1 : +1;
}
```

Якщо змінити активний фронт, переставити дроти або інвертувати входи,
знак також зміниться.

### 5.2. State machine

Надійніший X4 decoder зберігає попередній стан `AB`, читає новий і
визначає крок за таблицею переходів.

```text
index = (previousState << 2) | currentState
delta = transitionTable[index]
count += delta
previousState = currentState
```

Один із варіантів таблиці для послідовностей вище:

```cpp
constexpr int8_t transitionTable[16] = {
     0, -1, +1,  0,
    +1,  0,  0, -1,
    -1,  0,  0, +1,
     0, +1, -1,  0
};
```

`0` означає відсутність руху або недопустимий перехід. Таблиця не
відновлює гарантовано пропущені фронти, але не додає довільний крок для
переходу, де одночасно змінилися обидва біти.

## 6. Брязкіт контактів і фільтрація

Механічний контакт не перемикається один раз. Протягом короткого часу він
кілька разів замикається й розмикається:

```text
ідеально:  ____|‾‾‾‾‾
реально:   ____|_|‾|_|‾‾‾‾
```

Квадратурний decoder може сприйняти ці коливання як рух уперед-назад або
додаткові кроки.

### 6.1. Програмний debounce

Можливі підходи:

- ігнорувати фронти, що прийшли раніше мінімального інтервалу;
- приймати стан після кількох однакових samples;
- використовувати state machine та відкидати недопустимі переходи.

Занадто великий debounce interval призводить до втрати імпульсів під час
швидкого обертання. Для motor encoder просте блокування на кілька
мілісекунд зазвичай неприйнятне.

### 6.2. RC low-pass

RC-ланка пригнічує короткі імпульси:

```text
VCC
 │
 Rpull-up
 │
 ├──── GPIO
 │       │
encoder  C
 │       │
GND     GND
```

Основні співвідношення:

```text
τ = R × C
fc = 1 / (2πRC)
```

Більші `R` або `C` сильніше згладжують завади, але роблять фронти
повільнішими. Cutoff потрібно вибирати:

- нижче частот короткого брязкоту, який треба придушити;
- достатньо вище максимальної корисної частоти імпульсів енкодера.

RC не замінює перевірку максимальної швидкості. Повільний фронт біля
logic threshold може створити нові проблеми; за потреби додають
Schmitt-trigger buffer.

## 7. Максимальна частота сигналу

Для енкодера з `PPR`, швидкістю `RPM` і X4:

```text
edgeRate = PPR × 4 × RPM / 60
```

Наприклад, `600 PPR` при `3000 RPM`:

```text
edgeRate = 600 × 4 × 3000 / 60 = 120000 counts/s
```

ISR на кожний фронт уже створюватиме значне навантаження. Hardware
counter дозволяє рахувати імпульси незалежно від затримок application
code.

## 8. ESP32-S3 PCNT

`PCNT` — апаратна периферія pulse counter. В ESP32-S3 вона має:

- 8 незалежних units;
- 2 channels у кожному unit;
- 16-bit hardware counter;
- edge і level actions;
- glitch filter;
- high/low limits і watch points;
- software accumulator для розширення діапазону.

Один channel отримує edge signal і control/level signal. Для
квадратурного X4 decoder два channels одного unit налаштовують дзеркально:

- channel A рахує фронти `A`, а `B` визначає знак;
- channel B рахує фронти `B`, а `A` визначає знак.

### 8.1. Приклад конфігурації ESP-IDF

```cpp
#include "driver/pulse_cnt.h"
#include "esp_check.h"

static pcnt_unit_handle_t unit;
static pcnt_channel_handle_t channelA;
static pcnt_channel_handle_t channelB;

void encoderInit(int gpioA, int gpioB)
{
    const pcnt_unit_config_t unitConfig{
        .low_limit = -30000,
        .high_limit = 30000,
        .intr_priority = 0,
        .flags = {
            .accum_count = 1,
        },
    };
    ESP_ERROR_CHECK(pcnt_new_unit(&unitConfig, &unit));

    const pcnt_chan_config_t channelAConfig{
        .edge_gpio_num = gpioA,
        .level_gpio_num = gpioB,
    };
    ESP_ERROR_CHECK(
        pcnt_new_channel(unit, &channelAConfig, &channelA));

    const pcnt_chan_config_t channelBConfig{
        .edge_gpio_num = gpioB,
        .level_gpio_num = gpioA,
    };
    ESP_ERROR_CHECK(
        pcnt_new_channel(unit, &channelBConfig, &channelB));

    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(
        channelA,
        PCNT_CHANNEL_EDGE_ACTION_INCREASE,
        PCNT_CHANNEL_EDGE_ACTION_DECREASE));
    ESP_ERROR_CHECK(pcnt_channel_set_level_action(
        channelA,
        PCNT_CHANNEL_LEVEL_ACTION_KEEP,
        PCNT_CHANNEL_LEVEL_ACTION_INVERSE));

    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(
        channelB,
        PCNT_CHANNEL_EDGE_ACTION_DECREASE,
        PCNT_CHANNEL_EDGE_ACTION_INCREASE));
    ESP_ERROR_CHECK(pcnt_channel_set_level_action(
        channelB,
        PCNT_CHANNEL_LEVEL_ACTION_KEEP,
        PCNT_CHANNEL_LEVEL_ACTION_INVERSE));

    const pcnt_glitch_filter_config_t filterConfig{
        .max_glitch_ns = 1000,
    };
    ESP_ERROR_CHECK(pcnt_unit_set_glitch_filter(unit, &filterConfig));

    // Limits потрібні accumulator для корекції overflow.
    ESP_ERROR_CHECK(pcnt_unit_add_watch_point(unit, -30000));
    ESP_ERROR_CHECK(pcnt_unit_add_watch_point(unit, 30000));

    ESP_ERROR_CHECK(pcnt_unit_enable(unit));
    ESP_ERROR_CHECK(pcnt_unit_clear_count(unit));
    ESP_ERROR_CHECK(pcnt_unit_start(unit));
}

int getEncoderCount()
{
    int count = 0;
    ESP_ERROR_CHECK(pcnt_unit_get_count(unit, &count));
    return count;
}
```

У прикладі handles channels створюються **до** їх налаштування. Дії
каналів дають X4 decoding; якщо знак не відповідає фізичному напрямку,
його можна інвертувати.

`max_glitch_ns` — найбільша тривалість імпульсу, який filter має
ігнорувати. Надто велике значення відфільтрує корисні імпульси. Також
реальний допустимий діапазон залежить від clock PCNT і налаштувань power
management.

### 8.2. Limits, accumulator і watch points

Hardware counter має обмежену розрядність. Після досягнення high/low
limit unit генерує подію та продовжує роботу відповідно до конфігурації.
За `accum_count = true` driver може додавати пройдені діапазони до
software accumulator.

Щоб компенсація overflow працювала, high і low limits додають як watch
points. Інші watch points зручні для подій:

- кожен повний оберт;
- досягнення заданої позиції;
- контрольні межі механізму.

Callback watch point виконується в ISR context. У ньому не можна робити
блокувальні операції, довгі обчислення або звичайне логування. ISR лише
оновлює короткий стан чи будить task.

## 9. Розрахунок RPM

За фіксований часовий інтервал читають лічильник:

```text
deltaCount = currentCount - previousCount
deltaTimeSeconds = (currentTime - previousTime) / 1 s

revolutions = deltaCount / countsPerRevolution
RPM = revolutions × 60 / deltaTimeSeconds
```

Разом:

```text
RPM = deltaCount × 60
    / (countsPerRevolution × deltaTimeSeconds)
```

Знак `RPM` зберігає напрямок. Модуль значення — швидкість.

Приклад:

```text
PPR = 600
mode = X4
countsPerRevolution = 2400
deltaCount = 1200
deltaTime = 0.5 s

RPM = 1200 × 60 / (2400 × 0.5) = 60
```

### 9.1. Компроміс measurement window

- довше вікно дає стабільніше значення, але повільну реакцію;
- коротше вікно швидше реагує, але має сильніше quantization noise;
- на малій швидкості краще вимірювати час між фронтами;
- на середній і високій швидкості зручно рахувати `Δcount` за відомий
  інтервал.

Для керування мотором RPM часто додатково фільтрують moving average або
low-pass filter, не втрачаючи потрібну bandwidth control loop.

## 10. Практичні правила

1. Перевірити, що саме означає `PPR/CPR` у datasheet.
2. Визначити максимальний `edgeRate` до вибору software ISR або PCNT.
3. Не виконувати важку роботу в ISR.
4. Для контактного енкодера передбачити hardware/software debounce.
5. Не ставити RC, не перевіривши максимальну корисну частоту.
6. Читати shared software counter атомарно.
7. Використовувати signed type для напрямку.
8. Враховувати overflow лічильника.
9. Після старту виконати homing, якщо потрібна абсолютна механічна
   позиція.
10. Перевірити знак напрямку на реальному механізмі.

## 11. Застосування

- вимірювання швидкості DC-мотора;
- odometry коліс мобільного робота;
- ручка меню;
- контроль положення конвеєра;
- зворотний зв'язок у приводах;
- вимірювання довжини подачі матеріалу;
- ручне колесо CNC.

## 12. Основні терміни

| Термін | Значення |
| --- | --- |
| Incremental encoder | Датчик відносної зміни позиції |
| Quadrature | Два сигнали зі зсувом фази приблизно 90° |
| PPR | Періоди або pulses за оберт; значення треба звіряти з datasheet |
| CPR | Counts за оберт; термін залежить від виробника |
| X1/X2/X4 | Кількість врахованих фронтів на один період |
| Debounce | Усунення хибних перемикань механічного контакту |
| PCNT | Апаратний pulse counter ESP32 |
| Watch point | Значення counter, досягнення якого створює подію |
| RPM | Revolutions per minute |
| Homing | Пошук відомої механічної нульової позиції |

## 13. Відео

[![Енкодери, частина 1](https://img.youtube.com/vi/73GG6P8wxvc/hqdefault.jpg)](https://www.youtube.com/watch?v=73GG6P8wxvc)

[![Енкодери, частина 2](https://img.youtube.com/vi/3SXpiAlK_QA/hqdefault.jpg)](https://www.youtube.com/watch?v=3SXpiAlK_QA)

[![Принцип роботи інкрементального енкодера](https://img.youtube.com/vi/Xbfnxbjjm9s/hqdefault.jpg)](https://www.youtube.com/watch?v=Xbfnxbjjm9s)

[![Rotary encoder з ESP32-S3](https://img.youtube.com/vi/77VYMpIAbq4/hqdefault.jpg)](https://www.youtube.com/watch?v=77VYMpIAbq4)

## 14. Джерела

- [ESP-IDF: Pulse Count Controller](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/pcnt.html)
- [Build Electronic Circuits: Arduino Rotary Encoder](https://www.build-electronic-circuits.com/arduino-rotary-encoder/)
- [DroneBot Workshop: Rotary Encoders](https://dronebotworkshop.com/rotary-encoders-arduino/)
- [ESP32IO: ESP32 Rotary Encoder](https://esp32io.com/tutorials/esp32-rotary-encoder)
