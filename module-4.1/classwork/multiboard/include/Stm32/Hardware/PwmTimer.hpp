#pragma once

#include <cstdint>

#include "Core/Hardware/IPwmOutput.hpp"
#include "stm32f4xx_hal.h"

struct PwmTimerConfig {
    TIM_TypeDef* instance;
    std::uint32_t channel;
    GPIO_TypeDef* port;
    std::uint16_t pin;
    std::uint8_t alternate;
    std::uint32_t frequencyHz;
    std::uint32_t counterFrequencyHz;
    bool triggerOnUpdate;
};

class PwmTimer final : public IPwmOutput {
public:
    explicit PwmTimer(const PwmTimerConfig& config);

    bool init() override;
    void setDuty(
        std::uint16_t value,
        std::uint16_t maxValue) override;

private:
    bool start();
    bool enableClocks() const;
    std::uint32_t timerClockHz() const;

    TIM_HandleTypeDef timer_{};
    const PwmTimerConfig config_;
};
