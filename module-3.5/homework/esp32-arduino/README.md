# ESP32-S3 Arduino

- `GPIO4 / ADC1_CH3` — potentiometer;
- `GPIO16` — SG90 LEDC PWM;
- USB Serial — лог;
- LEDC: `50 Hz`, `14 bit`.

```bash
pio run
pio run --target upload
pio device monitor --baud 115200
```
