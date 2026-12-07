#include "Esp32/Hardware/LedcTone.hpp"

#include <Arduino.h>

LedcTone::LedcTone(const LedcToneConfig& config)
    : config_(config)
{
}

bool LedcTone::init()
{
    if (!ledcAttachChannel(
            config_.pin,
            config_.initialFrequencyHz,
            config_.resolutionBits,
            config_.channel)) {
        return false;
    }

    stop();
    return true;
}

void LedcTone::setFrequency(std::uint32_t frequencyHz)
{
    if (frequencyHz == 0) {
        stop();
        return;
    }
    ledcWriteTone(config_.pin, frequencyHz);
}

void LedcTone::stop()
{
    ledcWriteTone(config_.pin, 0);
}
