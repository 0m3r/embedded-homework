#pragma once

#include "stm32f4xx_hal.h"

namespace Board {
void init();
bool startSampling();
ADC_HandleTypeDef& adc();
UART_HandleTypeDef& uart();
}
