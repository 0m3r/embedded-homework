#include "Core/Hardware/PositionalServo.hpp"

PositionalServo::PositionalServo(
    IPwmOutput& output,
    const PositionalServoConfig& config)
    : output_(output),
      config_(config)
{
}

bool PositionalServo::init()
{
    if (config_.minimumPulseUs >= config_.maximumPulseUs ||
        config_.maximumAngleDegrees == 0 ||
        config_.periodUs <= config_.maximumPulseUs ||
        !output_.init()) {
        return false;
    }

    writeAngle(config_.maximumAngleDegrees / 2U);
    return true;
}

bool PositionalServo::setCommand(std::int16_t angleDegrees)
{
    if (angleDegrees < 0) {
        angleDegrees = 0;
    } else if (angleDegrees > maximumCommand()) {
        angleDegrees = maximumCommand();
    }

    const auto requested = static_cast<std::uint16_t>(angleDegrees);
    const auto difference =
        requested > angleDegrees_
            ? requested - angleDegrees_
            : angleDegrees_ - requested;
    if (difference < config_.deadbandDegrees) {
        return false;
    }

    writeAngle(requested);
    return true;
}

ServoMode PositionalServo::mode() const
{
    return ServoMode::Positional;
}

std::int16_t PositionalServo::minimumCommand() const
{
    return 0;
}

std::int16_t PositionalServo::maximumCommand() const
{
    return static_cast<std::int16_t>(config_.maximumAngleDegrees);
}

std::int16_t PositionalServo::command() const
{
    return static_cast<std::int16_t>(angleDegrees_);
}

std::uint16_t PositionalServo::pulseMicroseconds() const
{
    return pulseUs_;
}

void PositionalServo::writeAngle(std::uint16_t angleDegrees)
{
    const auto pulseSpan = static_cast<std::uint32_t>(
        config_.maximumPulseUs - config_.minimumPulseUs);
    pulseUs_ = static_cast<std::uint16_t>(
        config_.minimumPulseUs +
        (pulseSpan * angleDegrees +
         config_.maximumAngleDegrees / 2U) /
            config_.maximumAngleDegrees);
    angleDegrees_ = angleDegrees;
    output_.setDuty(pulseUs_, config_.periodUs);
}
