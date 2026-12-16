#pragma once

#include <cstdint>

#include "Core/Hardware/IEncoderCounter.hpp"
#include "driver/gpio.h"
#include "driver/pulse_cnt.h"

struct PcntEncoderConfig {
    gpio_num_t pinA;
    gpio_num_t pinB;
    std::int32_t lowLimit;
    std::int32_t highLimit;
    std::uint32_t maximumGlitchNanoseconds;
    bool reverse;
};

class PcntEncoder final : public IEncoderCounter {
public:
    explicit PcntEncoder(const PcntEncoderConfig& config);

    bool init() override;
    std::int32_t readDelta() override;

private:
    bool configureChannels();

    const PcntEncoderConfig config_;
    pcnt_unit_handle_t unit_ = nullptr;
    pcnt_channel_handle_t channelA_ = nullptr;
    pcnt_channel_handle_t channelB_ = nullptr;
    std::int32_t lastCount_ = 0;
};
