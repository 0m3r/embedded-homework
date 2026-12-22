#pragma once

#include <cstdint>

#include "Core/Hardware/IEncoderCounter.hpp"
#include "stm32f4xx_hal.h"

struct EncoderTimerConfig {
    TIM_TypeDef* instance;
    GPIO_TypeDef* port;
    std::uint16_t channel1Pin;
    std::uint16_t channel2Pin;
    std::uint8_t alternate;
    std::uint8_t inputFilter;
};

class EncoderTimer final : public IEncoderCounter {
public:
    explicit EncoderTimer(const EncoderTimerConfig& config);

    bool init() override;
    std::int32_t readDelta() override;

private:
    bool enableClocks() const;

    TIM_HandleTypeDef timer_{};
    EncoderTimerConfig config_;
    std::uint16_t lastCounter_ = 0;
};
