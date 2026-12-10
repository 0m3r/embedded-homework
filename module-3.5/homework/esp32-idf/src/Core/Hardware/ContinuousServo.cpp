#include "Core/Hardware/ContinuousServo.hpp"

namespace {
constexpr std::int16_t MaximumSpeedPermille = 1'000;
}

ContinuousServo::ContinuousServo(
    IPwmOutput& output,
    const ContinuousServoConfig& config)
    : output_(output),
      config_(config)
{
}

bool ContinuousServo::init()
{
    if (config_.minimumPulseUs >= config_.neutralPulseUs ||
        config_.neutralPulseUs >= config_.maximumPulseUs ||
        config_.deadbandPermille > MaximumSpeedPermille ||
        config_.periodUs <= config_.maximumPulseUs ||
        !output_.init()) {
        return false;
    }

    writeSpeed(0);
    return true;
}

bool ContinuousServo::setCommand(std::int16_t speedPermille)
{
    if (speedPermille < -MaximumSpeedPermille) {
        speedPermille = -MaximumSpeedPermille;
    } else if (speedPermille > MaximumSpeedPermille) {
        speedPermille = MaximumSpeedPermille;
    }

    const auto magnitude =
        speedPermille < 0 ? -speedPermille : speedPermille;
    if (magnitude <= config_.deadbandPermille) {
        speedPermille = 0;
    }

    const auto difference =
        speedPermille > speedPermille_
            ? speedPermille - speedPermille_
            : speedPermille_ - speedPermille;
    if (speedPermille != 0 &&
        difference < config_.deadbandPermille) {
        return false;
    }
    if (speedPermille == speedPermille_) {
        return false;
    }

    writeSpeed(speedPermille);
    return true;
}

ServoMode ContinuousServo::mode() const
{
    return ServoMode::ContinuousRotation;
}

std::int16_t ContinuousServo::minimumCommand() const
{
    return -MaximumSpeedPermille;
}

std::int16_t ContinuousServo::maximumCommand() const
{
    return MaximumSpeedPermille;
}

std::int16_t ContinuousServo::command() const
{
    return speedPermille_;
}

std::uint16_t ContinuousServo::pulseMicroseconds() const
{
    return pulseUs_;
}

void ContinuousServo::writeSpeed(std::int16_t speedPermille)
{
    if (speedPermille < 0) {
        const auto span = static_cast<std::uint32_t>(
            config_.neutralPulseUs - config_.minimumPulseUs);
        pulseUs_ = static_cast<std::uint16_t>(
            config_.neutralPulseUs -
            span * static_cast<std::uint16_t>(-speedPermille) /
                MaximumSpeedPermille);
    } else {
        const auto span = static_cast<std::uint32_t>(
            config_.maximumPulseUs - config_.neutralPulseUs);
        pulseUs_ = static_cast<std::uint16_t>(
            config_.neutralPulseUs +
            span * static_cast<std::uint16_t>(speedPermille) /
                MaximumSpeedPermille);
    }

    speedPermille_ = speedPermille;
    output_.setDuty(pulseUs_, config_.periodUs);
}
