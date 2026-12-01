#include "Esp32/Hardware/Led.hpp"

#include <Arduino.h>

Led::Led(std::uint8_t pin)
    : pin_(pin)
{
}

void Led::init()
{
    pinMode(pin_, OUTPUT);
    set(false);
}

void Led::set(bool on)
{
    on_ = on;
    digitalWrite(pin_, on_ ? HIGH : LOW);
}

bool Led::isOn() const
{
    return on_;
}
