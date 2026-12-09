# Теорія — надійний embedded-застосунок

Гнучкий слот об'єднує GPIO, ADC, debounce, filtering, hysteresis,
nonblocking timing і watchdog в одну систему.

## Розподіл відповідальностей

- `Button` — raw input, debounce, press/hold events;
- `Ldr` — sampling і filtering ADC;
- `Led` — фізичний output;
- application — правила взаємодії компонентів;
- watchdog — виявлення зависання, не заміна коректної логіки.

Компоненти не повинні блокувати цикл. Кожен `update()` швидко перевіряє,
чи настав час роботи, виконує мінімальну дію й повертає керування.

## Події замість рівнів

Рівень кнопки існує постійно, а `pressed`, `released` і `long press` —
одноразові події. Їх треба формувати після debounce, інакше один
механічний рух породить кілька команд.

## Sensor validity

Raw value `0` не завжди означає несправність: це може бути допустима
напруга. Fault detection має враховувати схему, діапазон і тривалість
аномалії. Кілька послідовних invalid samples надійніші за реакцію на
один sample.

## Watchdog

Watchdog reset потрібен лише після успішної ітерації critical work.
Якщо годувати його з окремого timer незалежно від application, зависла
логіка може залишитися непоміченою. Після reset логують reset reason,
а outputs переводять у безпечний стан.

## Надійність

- фіксовані sampling periods;
- rollover-safe порівняння `now - previous`;
- hysteresis для threshold;
- filtering без надмірної latency;
- fail-safe output при sensor fault;
- bounded execution time;
- діагностичні логи без flooding.
