# Classwork — ESP-IDF PCNT + LEDC

Завдання повторює Module 3.6 на ESP32-S3:

```text
EC11 CLK/DT
  → ESP-IDF pulse_cnt, quadrature X4
  → PcntEncoder
  → IncrementalEncoder
  → EncoderServoController
  → Sg90
  → LedcPwm
  → ESP-IDF LEDC, 50 Hz
```

## Що взято з коду викладача

- native headers `driver/pulse_cnt.h`, `driver/ledc.h`, FreeRTOS;
- PCNT unit із limits `-32768…32767`;
- два PCNT channels для підрахунку обох фронтів A і B;
- quadrature actions `KEEP/INVERSE`, тобто режим X4;
- hardware glitch filter `10000 ns`;
- LEDC low-speed timer, channel 0, resolution 14 bit, frequency `50 Hz`;
- SG90 pulse range `500…2400 µs`;
- task period `10 ms`;
- pinout: CLK `GPIO4`, DT `GPIO5`, SG90 `GPIO18`.

## Що збережено з нашого Module 3.6

Teacher example реалізує всю логіку в одному `app_main()`. Тут вона
розділена без зміни поведінки:

| Рівень | Відповідальність |
| --- | --- |
| `PcntEncoder` | native PCNT та hardware delta |
| `IncrementalEncoder` | position limits і counts-to-detents |
| `EncoderServoController` | `5°` на один detent |
| `Sg90` | angle-to-pulse conversion |
| `LedcPwm` | native LEDC duty |
| `Application` | composition і UART logs |

`Core` не містить ESP-IDF headers. Відмінності платформи ізольовано в
`EspIdf`.

## Важливі уточнення

- `#include “...”` з typographic quotes у конспекті замінено на звичайні
  ASCII quotes `#include "..."`;
- позиція стартує з `90°`, обмежується `0…180°`;
- servo оновлюється після повного detent, не після кожного quadrature
  edge;
- великий delta при переході PCNT limit ігнорується, як у teacher code;
- `EncoderReverse` у `Config.hpp` змінює фізичний напрямок без
  перестановки дротів.
