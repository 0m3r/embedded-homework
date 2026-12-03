# ADC graph tool

`plot_adc.py` читає serial log і створює dependency-free SVG із:

- manual та calibrated voltage;
- calibration residual;
- relative error.

```bash
python plot_adc.py input.log -o adc-calibration.svg \
  --title "ESP32-S3 ADC calibration"
```
