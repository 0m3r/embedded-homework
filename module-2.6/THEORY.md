# Теорія — debounce таймерами

Contact bounce створює серію edges замість однієї події. Тривалість
залежить від кнопки й умов, тому фіксоване «типове» число перевіряють
вимірюванням або datasheet.

![Брязкіт контакту та стабільний стан після debounce](docs/debounce-waveform.svg)

## Підходи

1. **RC + Schmitt trigger** — hardware filtering.
2. **Time-based** — прийняти стан, якщо він стабільний заданий час.
3. **FSM** — явно моделювати released, validating press, pressed і
   validating release.

One-shot timer після edge запускає інтервал debounce. Після timeout код
повторно читає GPIO: подія підтверджується лише за стабільного рівня.
ISR лише фіксує edge/запускає timer; application callback формує event.

```text
edge → arm one-shot → timeout → sample → accept/reject
```

`delay()` у ISR або main loop блокує інші задачі. `volatile` не робить
shared data atomic; доступ між ISR і main захищають platform-specific
critical section або atomic operation.

## Відео

[![Debounce](https://img.youtube.com/vi/FiAY5b4TF08/hqdefault.jpg)](https://www.youtube.com/watch?v=FiAY5b4TF08)

[![Button debounce](https://img.youtube.com/vi/MuCgtTNDP04/hqdefault.jpg)](https://www.youtube.com/watch?v=MuCgtTNDP04)

## Матеріали

- [Contact bounce](https://www.allaboutcircuits.com/textbook/digital/chpt-4/contact-bounce/)
- [Reusable debounce algorithm](https://www.beningo.com/7-steps-to-create-a-reusable-debounce-algorithm/)
