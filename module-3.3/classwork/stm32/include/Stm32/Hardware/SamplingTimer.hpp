#pragma once

#include <cstdint>

#include "stm32f4xx_hal.h"

class SamplingTimer {
public:
    explicit SamplingTimer(TIM_TypeDef* instance);

    bool init(std::uint32_t frequencyHz);
    bool start();

private:
    TIM_TypeDef* const instance_;
    TIM_HandleTypeDef timer_{};
};
