#pragma once

#include <cstdint>

#include "stm32f4xx_hal.h"

class SamplingTimer {
public:
    bool init(std::uint32_t frequencyHz);
    bool start();

private:
    TIM_HandleTypeDef timer_{};
};
