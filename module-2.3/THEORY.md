# Теорія — Superloop

## Blocking

`delay()`, busy wait і довга функція затримують усі інші задачі одного
потоку. Input може бути пропущений, output — оновлений запізно.

## Кооперативна модель

```cpp
void loop() {
    button.update();
    sensor.update();
    controller.update();
    led.update();
}
```

Кожен component:

1. перевіряє input або deadline;
2. виконує малу порцію роботи;
3. зберігає state;
4. швидко повертає control.

Це не справжнє parallel execution, а швидке чергування bounded tasks.

## Nonblocking timing

```cpp
if (millis() - previous >= interval) {
    previous += interval;
    runPeriodicWork();
}
```

Unsigned subtraction коректно переживає counter rollover. `previous =
now` зменшує burst після затримки, але накопичує drift; вибір залежить
від потрібної semantics.

## Polling та interrupts

Polling простіший і детермінований, якщо loop гарантовано швидший за
найкоротшу подію. Interrupt потрібен для подій, які можуть бути
пропущені або вимагають малої latency. ISR передає подію в superloop,
де виконується основна робота.

## Відео

[![Nonblocking Arduino](https://img.youtube.com/vi/kSghXUExrIE/hqdefault.jpg)](https://www.youtube.com/watch?v=kSghXUExrIE&t=248s)

## Матеріали

- [Blink Without Delay](https://docs.arduino.cc/built-in-examples/digital/BlinkWithoutDelay)
- [Super Loop Architecture](https://en.wikibooks.org/wiki/Embedded_Systems/Super_Loop_Architecture)
