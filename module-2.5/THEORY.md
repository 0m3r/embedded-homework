# Теорія — апаратні таймери

Hardware timer — counter, який тактується незалежно від application
code. Clock проходить prescaler, counter порівнюється з alarm/compare
value і може створити interrupt або hardware output event.

```text
timer tick = source clock / prescaler
event period = ticks / timer tick
```

## Режими

- one-shot — одна подія;
- periodic/auto-reload — повторювана подія;
- up/down counter;
- input capture — timestamp зовнішнього edge;
- output compare — подія при збігу;
- PWM — hardware-controlled period і duty.

Назви та можливості залежать від peripheral конкретного MCU.

## Timer ISR

ISR очищає interrupt flag, фіксує мінімальну подію й повертається.
Важкі обчислення, logging та driver calls виконуються у main loop/task.
Частота interrupt має залишати CPU достатньо часу для application.

## `millis()` проти hardware timer

`millis()` зручний для soft deadlines і UI logic. Hardware timer
потрібен для precise periodic events, capture/compare або сигналу,
який має генеруватися без jitter application. Сам interrupt також має
latency, тому найточніші waveforms створює peripheral output, не ISR.

## Watchdog

Watchdog — спеціальний timer для виявлення зависання. Application
refreshes його лише після успішного проходження critical work. Timeout
має враховувати worst-case execution time, але не приховувати deadlock.

## Відео

[![Arduino timer](https://img.youtube.com/vi/QLZhfZHLMfY/hqdefault.jpg)](https://www.youtube.com/watch?v=QLZhfZHLMfY)

[![Hardware timers](https://img.youtube.com/vi/KyjyszEGFvM/hqdefault.jpg)](https://www.youtube.com/watch?v=KyjyszEGFvM)

[![ESP32 timers](https://img.youtube.com/vi/IdL0_ZJ7V2s/hqdefault.jpg)](https://www.youtube.com/watch?v=IdL0_ZJ7V2s)
