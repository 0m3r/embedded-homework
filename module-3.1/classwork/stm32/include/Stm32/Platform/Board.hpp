#pragma once

#include "stm32f4xx_hal.h"

namespace Board {
void init();
ADC_HandleTypeDef& adc();
UART_HandleTypeDef& uart();
}
