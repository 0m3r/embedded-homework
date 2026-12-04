#pragma once

#include <cstdint>

#include "stm32f4xx_hal.h"

class PwmLed {
public:
    bool init(std::uint32_t frequencyHz);
    bool start();
    void setDuty(std::uint16_t value, std::uint16_t maxValue);

private:
    TIM_HandleTypeDef timer_{};
};
