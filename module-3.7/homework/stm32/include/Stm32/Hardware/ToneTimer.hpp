#pragma once

#include <cstdint>

#include "Core/Audio/IToneOutput.hpp"
#include "stm32f4xx_hal.h"

struct ToneTimerConfig {
    TIM_TypeDef* instance;
    std::uint32_t channel;
    GPIO_TypeDef* port;
    std::uint16_t pin;
    std::uint8_t alternate;
    std::uint32_t counterFrequencyHz;
};

class ToneTimer final : public IToneOutput {
public:
    explicit ToneTimer(const ToneTimerConfig& config);

    bool init() override;
    void setFrequency(std::uint32_t frequencyHz) override;
    void stop() override;

private:
    bool enableClocks() const;
    std::uint32_t timerClockHz() const;

    TIM_HandleTypeDef timer_{};
    const ToneTimerConfig config_;
    std::uint32_t actualCounterFrequencyHz_ = 0;
};
