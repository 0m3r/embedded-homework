#include "Core/Hardware/Motor.hpp"

Motor::Motor(IPwmOutput& output)
    : output_(output)
{
}

bool Motor::init()
{
    return output_.init();
}

void Motor::setSpeed(
    std::uint16_t value,
    std::uint16_t maxValue)
{
    output_.setDuty(value, maxValue);
    running_ = value != 0 && maxValue != 0;
}

void Motor::stop()
{
    output_.setDuty(0, 1);
    running_ = false;
}

bool Motor::isRunning() const
{
    return running_;
}
