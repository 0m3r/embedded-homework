# STM32F411

- `PA0` — potentiometer ADC;
- `PA1 / TIM2_CH2` — SG90 PWM;
- `PA2 / USART2_TX` і USB CDC — лог;
- TIM2: `50 Hz`, counter clock `1 MHz`, resolution `1 µs`.

```bash
pio run
pio run --target upload
```
