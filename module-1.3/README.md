# Модуль 1.3 — перша програма на ESP32-S3

Вступ до мікроконтролера ESP32-S3, PlatformIO, firmware upload, GPIO та
класичної програми Blink.

## Матеріали

- [`THEORY.md`](THEORY.md) — MCU, firmware, build pipeline, PlatformIO,
  Arduino framework, GPIO та Blink;
- [`task-01`](task-01) — перший PlatformIO-проєкт;
- [`task-02`](task-02) — другий PlatformIO-проєкт.

## Зовнішній LED

```text
GPIO15 ── 220–330 Ω ──|>|── GND
```

Перед підключенням перевірте pinout конкретної dev board. Вбудований
LED може бути підключений до іншого GPIO або бути адресним RGB LED.
