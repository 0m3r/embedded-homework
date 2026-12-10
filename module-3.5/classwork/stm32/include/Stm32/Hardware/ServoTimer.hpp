#pragma once

#include "Core/Hardware/IPwmOutput.hpp"
#include "stm32f4xx_hal.h"

class ServoTimer final : public IPwmOutput {
public:
    bool init() override;
    void setDuty(
        std::uint16_t value,
        std::uint16_t maxValue) override;

private:
    std::uint32_t timerClockHz() const;

    TIM_HandleTypeDef timer_{};
};
