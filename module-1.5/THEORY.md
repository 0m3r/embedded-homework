# Теорія — сигнали, осцилограф і кнопка

## Сигнал у часовій області

Сигнал у часовій області — залежність напруги від часу:

```text
vertical axis   → voltage
horizontal axis → time
```

GPIO не вимірює форму напруги. Вхідний buffer порівнює її з порогами,
визначеними datasheet, і повертає логічний `LOW` або `HIGH`. Поріг не
можна універсально вважати рівним `VDD / 2`.

## Осцилограф і логічний аналізатор

| Інструмент | Що захоплює | Для чого підходить |
| --- | --- | --- |
| Осцилограф | напругу в часі | amplitude, noise, overshoot, rise/fall time |
| Логічний аналізатор | дискретні `0`/`1` | багато каналів, timing, protocol decode |

Осцилограф показує, що електрично відбувається з лінією. Логічний
аналізатор показує, як захоплений сигнал інтерпретується відносно його
порогів.

Прилади мають різні bandwidth, sample rate і memory depth. Не кожен
осцилограф працює на gigasamples per second, а недостатня частота
дискретизації може приховати короткий імпульс.

## Основні налаштування осцилографа

- **Volts/Div** — напруга на одну вертикальну поділку.
- **Time/Div** — час на одну горизонтальну поділку.
- **Vertical position** — положення нульового рівня каналу.
- **Trigger level** — напруга, перетин якої запускає захоплення.
- **Trigger slope** — rising або falling edge.
- **Coupling** — для GPIO зазвичай використовують DC coupling.

Для кнопки з pull-up зручно почати приблизно з `1 V/div`,
`10 ms/div`, falling-edge trigger і рівня trigger між LOW та HIGH.
Потім `Time/Div` зменшують, щоб роздивитися bounce.

## Безпечне підключення

1. З'єднати GND плати та GND приладу.
2. Під'єднати probe tip або logic input до сигналу.
3. Перевірити допустимий input range і threshold приладу.
4. Використовувати короткий ground lead для швидких фронтів.

> Ground clip звичайного настільного осцилографа часто з'єднаний із
> protective earth. Його не можна чіпляти до довільного вузла схеми:
> це може створити short circuit. У низьковольтній USB-живленій схемі
> його під'єднують до GND після перевірки topology.

## Фронти

- **Rising edge** — перехід `LOW → HIGH`.
- **Falling edge** — перехід `HIGH → LOW`.

Фронт не є миттєвим. Rise time часто вимірюють між 10% і 90% amplitude,
fall time — між 90% і 10%. Результат залежить від source impedance,
capacitance, probe і bandwidth приладу.

Для active-low кнопки з pull-up:

```text
released → HIGH
pressed  → falling edge → LOW
release  → rising edge  → HIGH
```

## Часові параметри

Для **періодичного** сигналу:

```text
frequency: f = 1 / T
duty cycle: D = tHIGH / T × 100%
```

- `T` — період між однаковими точками сусідніх циклів;
- `f` — кількість циклів за секунду;
- `tHIGH` / `tLOW` — тривалість відповідного рівня;
- меандр — прямокутний періодичний сигнал із duty cycle 50%.

Натискання кнопки зазвичай є нерегулярною подією, а не періодичним
сигналом. Для нього корисніше вимірювати pulse width, час між подіями та
тривалість bounce, а не приписувати кнопці frequency або duty cycle.

## Contact bounce

Механічні контакти під час натискання та відпускання можуть кілька разів
замикатися і розмикатися:

```text
HIGH ─────┐ ┌─┐   ┌────────
          └─┘ └───┘
             bounce
```

Типовий час часто становить одиниці або десятки мілісекунд, але не є
гарантованим `5–20 ms`: він залежить від кнопки, зношення, схеми та
способу натискання. Інтервал debounce треба виміряти або взяти з
datasheet із запасом.

### Як захопити bounce

1. Підключити кнопку з pull-up.
2. Встановити edge trigger на натискання.
3. Увімкнути single acquisition.
4. Почати з `10 ms/div`.
5. Натиснути кнопку кілька разів.
6. Курсорами виміряти час від першого edge до стабільного стану.
7. Повторити для release.

Sample rate має бути достатньо високим відносно найкоротшого імпульсу,
який потрібно побачити. Для надійного розпізнавання форми потрібні
кілька samples на найкоротшу подію, а не лише два.

## Nonblocking debounce

`delay(50)` може продемонструвати ідею, але блокує application та погано
масштабується. Краще підтверджувати стан після стабільного інтервалу:

```cpp
constexpr uint32_t debounceMs = 20;

bool rawState = HIGH;
bool stableState = HIGH;
uint32_t changedAt = 0;

void updateButton() {
    const bool sample = digitalRead(BUTTON_PIN);
    const uint32_t now = millis();

    if (sample != rawState) {
        rawState = sample;
        changedAt = now;
    }

    if (rawState != stableState && now - changedAt >= debounceMs) {
        stableState = rawState;

        if (stableState == LOW) {
            // Один підтверджений press event.
        }
    }
}
```

Для ISR handler:

- не виконувати debounce через `delay`;
- не друкувати великі повідомлення;
- зафіксувати мінімальну подію або timestamp;
- основну обробку виконати в main loop/task;
- забезпечити коректний доступ до shared state.

## Serial Plotter і MCU-осцилограф

Serial Plotter корисний для повільних sampled data, трендів і
демонстрацій. Він не показує справжню безперервну форму між samples і
може пропустити короткі pulses через sampling, buffering та serial
bandwidth.

DIY-осцилограф на ESP32 має ті самі фундаментальні обмеження: ADC input
range, bandwidth, sample rate, memory, calibration і вплив firmware.
Він не замінює осцилограф для перевірки швидких або небезпечних сигналів.

## Відео

### Осцилограф і генератор сигналів

[![Осцилограф і генератор](https://img.youtube.com/vi/Hw0tyaQJgx0/hqdefault.jpg)](https://www.youtube.com/watch?v=Hw0tyaQJgx0)

### Логічний аналізатор

[![Логічний аналізатор](https://img.youtube.com/vi/bOVcHbEco70/hqdefault.jpg)](https://www.youtube.com/watch?v=bOVcHbEco70)

### Кнопка та LED

[![Кнопка та LED](https://img.youtube.com/vi/cTEL89ot52Q/hqdefault.jpg)](https://www.youtube.com/watch?v=cTEL89ot52Q)

### Arduino Serial Plotter

[![Arduino Serial Plotter](https://img.youtube.com/vi/CAu4zhg_DIE/hqdefault.jpg)](https://www.youtube.com/watch?v=CAu4zhg_DIE)

### DIY ESP32 oscilloscope

[![DIY ESP32 oscilloscope](https://img.youtube.com/vi/gzO1Dx2ru8c/hqdefault.jpg)](https://www.youtube.com/watch?v=gzO1Dx2ru8c)

## Матеріали

- [Arduino Serial Plotter](https://docs.arduino.cc/software/ide-v2/tutorials/ide-v2-serial-plotter/)
- [Практикум з осцилографії](https://a-radio.com.ua/blog/shcho-take-ostsylohraf-i-dlia-choho-vykorystovuietsia/)
- [Логічні аналізатори](https://sea-tm.com.ua/lohichni-analizatory/)
- [Часова та частотна області сигналів](https://files.znu.edu.ua/files/Bibliobooks/Inshi78/0058527.pdf)

## Терміни

- **Time domain** — представлення сигналу як функції часу.
- **Trigger** — умова запуску захоплення.
- **Sample rate** — кількість samples за секунду.
- **Bandwidth** — діапазон частот, який прилад передає із заданою
  точністю.
- **Rising/falling edge** — перехід між логічними рівнями.
- **Pulse width** — тривалість імпульсу.
- **Contact bounce** — серія механічно спричинених переходів.
- **Debounce** — фільтрація bounce для отримання однієї логічної події.
