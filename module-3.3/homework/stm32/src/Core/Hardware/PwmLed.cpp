#include "Core/Hardware/PwmLed.hpp"

PwmLed::PwmLed(IPwmOutput& output)
    : output_(output)
{
}

bool PwmLed::init()
{
    return output_.init();
}

void PwmLed::setBrightness(
    std::uint16_t value,
    std::uint16_t maxValue)
{
    output_.setDuty(value, maxValue);
    on_ = value != 0 && maxValue != 0;
}

void PwmLed::set(bool on)
{
    output_.setDuty(on ? 1U : 0U, 1U);
    on_ = on;
}

bool PwmLed::isOn() const
{
    return on_;
}
