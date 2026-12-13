# STM32F411 — кодовий сейф

## Підключення

| Компонент | Контакт | STM32F411 |
| --- | --- | --- |
| EC11 | `DT` | `PB6 / TIM4_CH1` |
| EC11 | `CLK` | `PB7 / TIM4_CH2` |
| EC11 | `SW` | `PB8`, internal pull-up |
| EC11 | `VCC` | `3.3 V` |
| EC11 | `GND` | `GND` |
| SG90 | Signal | `PA1 / TIM2_CH2` |
| SG90 | VCC | зовнішні `5 V` |
| SG90 | GND | спільна GND |
| buzzer module | `S` | через `100 Ω` до `PA6 / TIM3_CH1` |
| buzzer module | `+` | `3.3 V` |
| buzzer module | `−` | `GND` |
| USB–UART RX | RX | `PA2 / USART2_TX` |

SG90 живиться від окремого стабілізованого джерела. GND джерела, SG90,
buzzer module, encoder і STM32 мають бути з'єднані.

Для мелодій потрібен passive buzzer module. Active buzzer відтворюватиме
лише власний фіксований tone.

## Введення PIN

PIN: `4268`. Початковий рядок консолі:

```text
PIN: 0
```

- обертання в одному напрямку: `0 → 1 → … → 9 → 0`;
- зміна напрямку: підтвердити цифру та почати наступну з `0`;
- натискання `SW`: скинути PIN і витратити спробу;
- `\b` замінює поточну цифру без нового рядка.

Приклад:

```text
PIN: 4 2 6 8
ACCESS GRANTED
```

## Реакції

| Подія | SG90 | Buzzer |
| --- | ---: | --- |
| запуск | `10°`, замкнено | тиша |
| правильний PIN | `90°`, відкрито | три висхідні ноти |
| помилка/reset | без зміни | дві низькі ноти |
| спроби вичерпано | `10°`, замкнено | alarm sequence |

Після lockout encoder і button ігноруються до reset MCU.

## Структура

- `Application/SafeController` — PIN state machine і три спроби;
- `Core/Sensor/IncrementalEncoder` — X4 counts у mechanical detents;
- `Core/Input/DebouncedButton` — polling debounce без interrupts;
- `Core/Audio/ToneSequence` — неблокуючі one-shot сигнали;
- `Stm32/Hardware` — TIM4, TIM2, TIM3, GPIO та UART adapters;
- `Stm32/Application` — composition root, logging і hardware reactions.

## Збірка

```bash
pio run -e stm32f411
```

## Прошивання

```bash
pio run -e stm32f411 -t upload
```

## UART

```bash
pio device monitor -b 115200
```

## Циферблат

Готові файли:

- [`safe-dial-a4.pdf`](../../docs/safe-dial-a4.pdf) — друкувати;
- [`safe-dial-a4.svg`](../../docs/safe-dial-a4.svg) — векторний оригінал.

У діалозі друку вибрати `Actual size` або `100%`; не використовувати
`Fit to page`. Контрольна лінія після друку має бути рівно `50 мм`.
