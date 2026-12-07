# Classwork — генерація напруги та звуку

У каталозі зібрано три реалізації генератора музичних нот:

- [`stm32`](stm32) — STM32F411 з STM32Cube HAL;
- [`esp32-arduino`](esp32-arduino) — ESP32-S3 з Arduino Core;
- [`esp32-idf`](esp32-idf) — ESP32-S3 з ESP-IDF.

STM32F411 та ESP32-S3 не мають вбудованого DAC. Тому для практичної
частини використовується hardware PWM:

```text
цифрова частота ноти → hardware PWM → RC-фільтр → пасивний зумер
```

## Підключення

```text
PWM GPIO ── 1 кΩ ──┬── S
                    │
                  100 нФ (104)
                    │
                   GND

3.3 V ───────────────── +
GND ─────────────────── -
```

| Платформа | PWM-вихід |
| --- | --- |
| STM32F411 | `PA1`, `TIM2_CH2` |
| ESP32-S3 Arduino | `GPIO15`, LEDC channel 0 |
| ESP32-S3 ESP-IDF | `GPIO15`, LEDC timer 0 / channel 0 |

Для `1 кΩ` і `100 нФ` частота зрізу RC-фільтра:

```text
fc = 1 / (2πRC) ≈ 1.59 кГц
```

## Архітектура

```text
Note[] → Melody → Buzzer → IToneOutput
                                  │
                 ┌────────────────┼───────────────┐
                 ↓                ↓               ↓
            ToneTimer        Arduino LEDC    ESP-IDF LEDC
```

Спільні Core-компоненти:

- `Note` — частота та тривалість;
- `Melody` — неблокуюча state machine;
- `Buzzer` — запуск і зупинка звуку;
- `IToneOutput` — платформонезалежний hardware contract.

Hardware adapters:

- `ToneTimer` змінює `ARR/CCR` таймера STM32;
- Arduino `LedcTone` використовує `ledcWriteTone()`;
- ESP-IDF `LedcTone` використовує LEDC driver.

## PWM і DAC — різниця

### PWM

GPIO перемикається лише між `0 V` і `3.3 V`. Середня напруга залежить
від duty cycle:

```text
Vaverage ≈ VDD × duty
```

Наприклад:

```text
25% → приблизно 0.825 V
50% → приблизно 1.650 V
75% → приблизно 2.475 V
```

RC-фільтр пригнічує високочастотні імпульси та залишає повільну зміну
середньої напруги.

### Справжній DAC

DAC безпосередньо встановлює один із дискретних рівнів напруги:

```text
Vout = Vref × code / (2^N − 1)
```

Для 12-бітного DAC із `Vref = 3.3 V`:

```text
code = 0    → 0 V
code = 2048 → приблизно 1.65 V
code = 4095 → приблизно 3.3 V
```

Фактичні крайні значення залежать від конкретного DAC, навантаження,
опорної напруги та вихідного буфера.

## Гіпотетичний приклад STM32 DAC

> Цей приклад **не запускається на STM32F411**, тому що в ньому немає
> DAC. Він показує типове налаштування для STM32, який має
> `DAC1_CHANNEL_1` на `PA4`.

### Конфігурація GPIO та DAC

```cpp
#include "stm32f4xx_hal.h"

#include <cstdint>

DAC_HandleTypeDef hdac;

bool initDac()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_DAC_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_4;
    gpio.Mode = GPIO_MODE_ANALOG;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &gpio);

    hdac.Instance = DAC;
    if (HAL_DAC_Init(&hdac) != HAL_OK) {
        return false;
    }

    DAC_ChannelConfTypeDef channel = {};
    channel.DAC_Trigger = DAC_TRIGGER_NONE;
    channel.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;

    if (HAL_DAC_ConfigChannel(
            &hdac,
            &channel,
            DAC_CHANNEL_1) != HAL_OK) {
        return false;
    }

    return HAL_DAC_Start(
               &hdac,
               DAC_CHANNEL_1) == HAL_OK;
}
```

### Встановлення напруги

```cpp
void setDacCode(std::uint16_t code)
{
    if (code > 4095U) {
        code = 4095U;
    }

    HAL_DAC_SetValue(
        &hdac,
        DAC_CHANNEL_1,
        DAC_ALIGN_12B_R,
        code);
}
```

Приклади:

```cpp
setDacCode(0);       // приблизно 0 V
setDacCode(2048);    // приблизно 1.65 V
setDacCode(4095);    // приблизно 3.3 V
```

Перетворення бажаної напруги в код:

```cpp
std::uint16_t millivoltsToDacCode(std::uint32_t millivolts)
{
    constexpr std::uint32_t VrefMillivolts = 3'300;
    constexpr std::uint32_t MaxCode = 4'095;

    if (millivolts > VrefMillivolts) {
        millivolts = VrefMillivolts;
    }

    return static_cast<std::uint16_t>(
        millivolts * MaxCode / VrefMillivolts);
}
```

```cpp
setDacCode(millivoltsToDacCode(1'000)); // приблизно 1.0 V
setDacCode(millivoltsToDacCode(2'500)); // приблизно 2.5 V
```

## Гіпотетична генерація waveform

Для повільної демонстрації можна послідовно подавати таблицю значень:

```cpp
constexpr std::uint16_t triangle[] = {
    0, 512, 1024, 1536, 2048,
    2560, 3072, 3584, 4095,
    3584, 3072, 2560, 2048,
    1536, 1024, 512
};
```

У production-рішенні CPU не повинен викликати `HAL_DAC_SetValue()` для
кожного sample вручну. Типова схема:

```text
TIM update event → DAC trigger → DMA → DAC data register → PA4
```

Timer задає sample rate, DMA циклічно передає LUT у DAC, а CPU лише
змінює таблицю або параметри відтворення.

## Гіпотетичний ESP32 із DAC

Оригінальний ESP32 має два 8-бітні DAC на `GPIO25` і `GPIO26`.
ESP32-S3, який використовується в роботі, цих каналів не має.

Спрощений приклад для оригінального ESP32 Arduino:

```cpp
dacWrite(25, 0);     // мінімальна напруга
dacWrite(25, 128);   // приблизно середина діапазону
dacWrite(25, 255);   // максимальна напруга
```

Реальна вихідна напруга не обов'язково досягає точно `0 V` і `3.3 V`.
Для сигналів із заданим sample rate краще використовувати continuous
mode/DMA відповідного SDK.

## Підсумок

| Підхід | Переваги | Недоліки |
| --- | --- | --- |
| PWM + RC | Є майже на кожному MCU, простий | Ripple, залежність від фільтра й навантаження |
| Вбудований DAC | Справжні рівні напруги, менше ripple | Є не на всіх MCU, обмежена вихідна потужність |
| Зовнішній DAC | Вища роздільність і якість | Додаткова мікросхема, I²C/SPI та вартість |

Детальні команди запуску наведені в README кожної платформної
реалізації.
