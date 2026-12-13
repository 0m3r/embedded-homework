#include "Esp32/Hardware/LedcPwm.hpp"

#include <Arduino.h>
#include <algorithm>

LedcPwm::LedcPwm(const LedcPwmConfig& config)
    : config_(config)
{
}

bool LedcPwm::init()
{
    return ledcAttachChannel(
        config_.pin,
        config_.frequencyHz,
        config_.resolutionBits,
        config_.channel);
}

void LedcPwm::setDuty(
    std::uint16_t value,
    std::uint16_t maxValue)
{
    if (maxValue == 0) {
        return;
    }

    value = std::min(value, maxValue);
    const auto maxDuty = (1UL << config_.resolutionBits) - 1UL;
    const auto duty =
        static_cast<std::uint32_t>(value) * maxDuty / maxValue;
    ledcWrite(config_.pin, duty);
}
