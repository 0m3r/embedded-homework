#include "Core/Hardware/Sg90.hpp"

Sg90::Sg90(IPwmOutput& output, const Sg90Config& config)
    : servo_{
          output,
          {
              config.minimumPulseUs,
              config.maximumPulseUs,
              MaximumAngleDegrees,
              config.deadbandDegrees,
              PeriodUs}}
{
}

bool Sg90::init()
{
    return servo_.init();
}

bool Sg90::setCommand(std::int16_t angleDegrees)
{
    return servo_.setCommand(angleDegrees);
}

ServoMode Sg90::mode() const
{
    return servo_.mode();
}

std::int16_t Sg90::minimumCommand() const
{
    return servo_.minimumCommand();
}

std::int16_t Sg90::maximumCommand() const
{
    return servo_.maximumCommand();
}

std::int16_t Sg90::command() const
{
    return servo_.command();
}

std::uint16_t Sg90::pulseMicroseconds() const
{
    return servo_.pulseMicroseconds();
}
