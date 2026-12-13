#pragma once

#include <cstdint>

#include "Core/Hardware/IEncoderCounter.hpp"
#include "driver/gpio.h"

struct EncoderGpioConfig {
    gpio_num_t pinA;
    gpio_num_t pinB;
};

class EncoderGpio final : public IEncoderCounter {
public:
    explicit EncoderGpio(const EncoderGpioConfig& config);

    bool init() override;
    std::int32_t readDelta() override;

private:
    std::uint8_t readState() const;

    const EncoderGpioConfig config_;
    std::uint8_t previousState_ = 0;
};
