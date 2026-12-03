#include "Esp32/Hardware/AnalogInput.hpp"

#include <Arduino.h>

AnalogInput::AnalogInput(
    std::uint8_t pin,
    std::uint32_t referenceMillivolts)
    : pin_(pin),
      referenceMillivolts_(referenceMillivolts)
{
}

void AnalogInput::init()
{
    analogReadResolution(12);
    analogSetPinAttenuation(pin_, ADC_11db);
}

bool AnalogInput::read(std::uint16_t& raw)
{
    raw = static_cast<std::uint16_t>(analogRead(pin_));
    return true;
}

bool AnalogInput::readCalibrated(
    std::uint16_t& raw,
    std::uint32_t& millivolts)
{
    raw = static_cast<std::uint16_t>(analogRead(pin_));
    millivolts = analogReadMilliVolts(pin_);
    return true;
}

std::uint16_t AnalogInput::maxCode() const
{
    return 4'095;
}

std::uint32_t AnalogInput::referenceMillivolts() const
{
    return referenceMillivolts_;
}
