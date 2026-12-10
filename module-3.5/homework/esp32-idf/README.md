# ESP32-S3 ESP-IDF

- `GPIO4 / ADC1_CH3` — potentiometer;
- `GPIO16` — SG90 LEDC PWM;
- `ESP_LOGI` — лог;
- LEDC: `50 Hz`, `14 bit`;
- `esp_timer`: update кожні `20 ms`.

```bash
pio run
pio run --target upload
pio device monitor --baud 115200
```
