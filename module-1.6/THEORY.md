# Теорія — ADC і вимірювання освітленості

## Аналоговий і цифровий сигнали

Фізичні величини — освітленість, температура, звук — зазвичай
змінюються неперервно. Мікроконтролер зберігає та обробляє дискретні
числа.

- **digital input** класифікує напругу як `LOW` або `HIGH`;
- **analog input** вимірює напругу та повертає один із цифрових кодів.

Digital input не відповідає на питання «чи є напруга». Він порівнює
напругу з гарантованими логічними порогами. Напруга між порогами може
мати невизначену інтерпретацію.

## Що робить ADC

ADC — аналого-цифровий перетворювач. Перетворення містить:

1. **sampling** — вимірювання сигналу в окремі моменти часу;
2. **quantization** — округлення amplitude до одного з доступних кодів;
3. **encoding** — представлення коду двійковим числом.

![Sampling і квантування аналогового сигналу](docs/adc-quantization.svg)

Для nominal 12-bit conversion:

```text
2¹² = 4096 кодів
raw range = 0…4095
```

Кількість кодів не дорівнює абсолютній точності. На результат впливають:

- quantization;
- noise;
- offset і gain error;
- integral/differential nonlinearity;
- reference variation;
- attenuation;
- calibration;
- source impedance;
- sample rate та налаштування driver.

## Чому `raw × 3.3 / 4095` — лише наближення

Навчальна формула:

```text
Vapprox = raw / 4095 × Vassumed
```

корисна для пояснення пропорції, але не гарантує реальну напругу.
Повний scale ADC не зобов'язаний точно дорівнювати `3.3 V`; measurable
range залежить від attenuation і характеристик конкретного chip.

Для вимірювання напруги:

- Arduino-ESP32: використати `analogReadMilliVolts()`, якщо API
  підтримує потрібний target і configuration;
- ESP-IDF: використати ADC calibration driver;
- для вимогливої задачі перевірити результат calibrated multimeter і
  врахувати sensor та divider tolerances.

Порівняння approximate formula з calibrated API у homework показує
похибку спрощеної моделі, а не двох незалежних лабораторних приладів.

## Attenuation і діапазон

Внутрішній attenuator розширює діапазон напруг, доступний ADC, але не
робить його ідеально лінійним і не дозволяє перевищувати electrical
limits GPIO.

Потрібно явно перевірити:

- attenuation, яку встановлює framework;
- effective measurable range для ESP32-S3;
- bit width;
- calibration scheme;
- допустиму напругу analog pad.

Не слід очікувати точних вимірювань на крайніх ділянках діапазону.
Корисний signal range краще розміщувати із запасом від rails.

## Sampling

ADC бачить не неперервну криву, а послідовність samples:

```text
analog signal → sample → quantize → raw code
```

Для відновлення band-limited signal sampling frequency має бути вища
за подвійну найвищу частоту сигналу. На практиці потрібен запас і
anti-alias filter перед ADC.

Освітленість від LDR змінюється повільно, тому інтервал `10–100 ms`
зазвичай достатній для керування світлом. Швидше sampling не усуває
noise автоматично.

## Фоторезистор

LDR змінює resistance залежно від освітлення:

```text
більше світла → менший resistance
менше світла → більший resistance
```

Ця залежність нелінійна, має великий tolerance, залежить від spectrum,
temperature та конкретного component. Без calibration схема дає
відносну оцінку «світліше/темніше», а не точні lux.

## Подільник напруги

ADC вимірює напругу, а не resistance. LDR і fixed resistor утворюють
подільник:

```text
3.3 V ── LDR ──┬── ADC
               │
             10 kΩ
               │
              GND
```

Якщо `R1` підключений до `Vin`, а `R2` — до GND:

```text
Vout = Vin × R2 / (R1 + R2)
```

Для наведеної орієнтації:

- світло зменшує `RLDR`, тому `Vout` зростає;
- темрява збільшує `RLDR`, тому `Vout` падає.

Якщо поміняти LDR і fixed resistor місцями, напрям зміни буде
протилежним. Код і thresholds мають відповідати реальній схемі.

Опір fixed resistor вибирають поблизу LDR resistance у потрібній
робочій точці. `10 kΩ` — зручний старт, а не універсально оптимальне
значення.

## ESP32-S3 ADC pins

ADC доступний лише на analog-capable GPIO. Для ESP32-S3 channel mapping
перевіряють у datasheet і документації ADC driver, а доступність
контакту — у schematic конкретної dev board.

Не можна переносити pinout або обмеження між original ESP32, ESP32-S2,
ESP32-S3 та різними module variants.

Твердження «ADC2 завжди не працює з Wi-Fi» відоме для original ESP32,
але не є універсальним правилом усієї родини. Для ESP32-S3 треба
перевірити актуальну документацію ESP-IDF, driver version та resource
sharing. Якщо вибір є, ADC1 часто спрощує portability.

У практичному проєкті використано GPIO2. Перед повторенням схеми треба
перевірити, що саме GPIO2 виведений і вільний на конкретній платі.

## Базове читання в Arduino

```cpp
constexpr uint8_t ldrPin = 2;

void setup() {
    Serial.begin(115200);
    analogReadResolution(12);
}

void loop() {
    const int raw = analogRead(ldrPin);
    const uint32_t millivolts = analogReadMilliVolts(ldrPin);

    Serial.printf("raw=%d, voltage=%lu mV\n", raw, millivolts);
    delay(100);
}
```

Конкретні ADC configuration functions і defaults залежать від версії
Arduino-ESP32. Їх треба звіряти з документацією встановленого core.

## Noise і фільтрація

ADC code може коливатися навіть за сталої освітленості. Причини:
electrical noise, power supply, wiring, LDR noise, ADC characteristics
та quantization.

### Moving average

```text
y[n] = (x[n] + x[n−1] + … + x[n−N+1]) / N
```

Зменшує випадкові коливання, але додає latency та розмиває швидкі
зміни. Running sum дозволяє оновлювати average без повторного
сумування всього buffer.

### Median filter

Median filter сортує непарну кількість останніх samples і бере середній
елемент. Добре прибирає поодинокі spikes, не усереднюючи їх amplitude.

### Фільтр не виправляє систематичну похибку

Усереднення зменшує random noise, але не усуває неправильну calibration,
offset, divider tolerance або saturation.

## Threshold і hysteresis

Один threshold може спричинити мерехтіння LED, коли filtered value
коливається біля межі. Hysteresis використовує два пороги:

```text
value < ON threshold   → LED ON
value > OFF threshold  → LED OFF
між порогами           → попередній стан
```

Пороги визначають експериментально для реальної схеми та потрібної
освітленості. Їх напрям залежить від орієнтації divider.

## Безпечне підключення

- живити divider від `3.3 V`, а не `5 V`;
- об'єднати GND;
- не перевищувати electrical limits analog input;
- не залишати ADC input floating;
- робити wires короткими;
- за потреби додати RC low-pass filter;
- перевірити, що input source impedance відповідає рекомендаціям ADC;
- не називати результат у lux без calibration і відповідної sensor
  model.

## Відео

### Фоторезистор та автоматичне світло

[![Фоторезистор та автоматичне світло](https://img.youtube.com/vi/OfSyZzIJacc/hqdefault.jpg)](https://www.youtube.com/watch?v=OfSyZzIJacc)

## Матеріали

- [ESP-IDF: ESP32-S3 ADC](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/adc_oneshot.html)
- [Arduino-ESP32 ADC API](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html)
- [Фоторезистор: принцип роботи](https://corelamps.com/elektronika/fotorezystor/)
- [Фоторезистор і шкала LED](https://arduino.ptngu.com/chapters/13/index.html)
- [Sampling і quantization](https://org2.knuba.edu.ua/mod/book/tool/print/index.php?id=23040&chapterid=126)

## Терміни

- **Analog signal** — сигнал із неперервною amplitude в межах моделі.
- **ADC** — перетворювач analog voltage на digital code.
- **Sampling** — вимірювання signal в окремі моменти часу.
- **Quantization** — відображення amplitude на скінченну множину кодів.
- **Resolution** — кількість bits або кодів ADC.
- **Quantization error** — різниця між input і найближчим quantized
  level.
- **Voltage divider** — два послідовні impedances, що формують частину
  input voltage.
- **LDR** — світлочутливий resistor.
- **Attenuation** — ослаблення input перед ADC.
- **Calibration** — компенсація відхилень ADC для оцінки напруги.
- **Hysteresis** — різні thresholds для перемикань у протилежних
  напрямках.
