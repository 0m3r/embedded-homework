# ESP32-S3 ESP-IDF — EC11 керує SG90

## Підключення

| Сигнал | ESP32-S3 | Peripheral |
| --- | --- | --- |
| EC11 CLK | `GPIO4` | PCNT edge A |
| EC11 DT | `GPIO5` | PCNT edge B |
| EC11 VCC | `3.3 V` | живлення |
| EC11 GND | `GND` | спільна земля |
| SG90 signal | `GPIO18` | LEDC channel 0 |

SG90 живиться від зовнішніх `5 V`. GND джерела, SG90, EC11 та ESP32-S3
мають бути з'єднані.

## Параметри

```text
PCNT mode          quadrature X4
glitch filter      10000 ns
counts per detent  4
degrees per detent 5°
position           0…144 counts
servo angle        0…180°
servo PWM          50 Hz, 14 bit
servo pulse        500…2400 µs
update period      10 ms
```

## Build, upload, monitor

```bash
pio run -e esp32s3
pio run -e esp32s3 -t upload
pio device monitor -b 115200
```
