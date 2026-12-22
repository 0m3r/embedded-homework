#pragma once

#include <cstdint>

#include "Core/Hardware/IPwmOutput.hpp"

struct LedcPwmConfig {
    std::uint8_t pin;
    std::uint8_t channel;
    std::uint32_t frequencyHz;
    std::uint8_t resolutionBits;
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
