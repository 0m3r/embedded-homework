#pragma once

#include <cstdint>

#include "Core/Hardware/IPwmOutput.hpp"
#include "driver/gpio.h"
#include "driver/ledc.h"

struct LedcPwmConfig {
    ledc_timer_t timer;
    ledc_channel_t channel;
    gpio_num_t pin;
    std::uint32_t frequencyHz;
    ledc_timer_bit_t resolution;
};

class LedcPwm final : public IPwmOutput {
public:
    explicit LedcPwm(const LedcPwmConfig& config);

    bool init() override;
    void setDuty(
        std::uint16_t value,
        std::uint16_t maxValue) override;

private:
    const LedcPwmConfig config_;
};
