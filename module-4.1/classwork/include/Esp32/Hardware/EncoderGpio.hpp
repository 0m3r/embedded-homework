#pragma once

#include <cstdint>

#include "Core/Hardware/IEncoderCounter.hpp"

struct EncoderGpioConfig {
    std::uint8_t pinA;
    std::uint8_t pinB;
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
