#include "Esp32/Hardware/DualLedOutput.hpp"

#include <Arduino.h>

DualLedOutput::DualLedOutput(const DualLedOutputConfig& config)
    : config_(config)
{
}

bool DualLedOutput::init()
{
    pinMode(config_.externalPin, OUTPUT);
    set(false);
    return true;
}

void DualLedOutput::set(bool on)
{
    digitalWrite(config_.externalPin, on ? HIGH : LOW);
    const auto brightness =
        on ? config_.rgbBrightness : std::uint8_t{0};
    rgbLedWrite(config_.rgbPin, brightness, 0, 0);
}
