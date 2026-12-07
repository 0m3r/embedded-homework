#pragma once

#include <cstdint>

#include "Core/Audio/IToneOutput.hpp"
#include "driver/gpio.h"
#include "driver/ledc.h"

struct LedcToneConfig {
    ledc_timer_t timer;
    ledc_channel_t channel;
    gpio_num_t pin;
    ledc_timer_bit_t resolution;
    std::uint32_t initialFrequencyHz;
};

class LedcTone final : public IToneOutput {
public:
    explicit LedcTone(const LedcToneConfig& config);

    bool init() override;
    void setFrequency(std::uint32_t frequencyHz) override;
    void stop() override;

private:
    const LedcToneConfig config_;
};
