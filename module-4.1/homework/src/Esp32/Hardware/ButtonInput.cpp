#include "Esp32/Hardware/ButtonInput.hpp"

#include <Arduino.h>

ButtonInput::ButtonInput(const ButtonInputConfig& config)
    : config_(config)
{
}

bool ButtonInput::init()
{
    pinMode(config_.pin, config_.activeLow ? INPUT_PULLUP : INPUT_PULLDOWN);
    return true;
}

bool ButtonInput::isPressed() const
{
    const auto level = digitalRead(config_.pin) == HIGH;
    return config_.activeLow ? !level : level;
}
