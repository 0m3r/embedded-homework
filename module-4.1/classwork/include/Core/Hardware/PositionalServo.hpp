#pragma once

#include "Core/Hardware/IPwmOutput.hpp"
#include "Core/Hardware/IServo.hpp"

struct PositionalServoConfig {
    std::uint16_t minimumPulseUs;
    std::uint16_t maximumPulseUs;
    std::uint16_t maximumAngleDegrees;
    std::uint16_t deadbandDegrees;
    std::uint16_t periodUs;
};

class PositionalServo final : public IServo {
public:
    PositionalServo(
        IPwmOutput& output,
        const PositionalServoConfig& config);

    bool init() override;
    bool setCommand(std::int16_t angleDegrees) override;
    ServoMode mode() const override;
    std::int16_t minimumCommand() const override;
    std::int16_t maximumCommand() const override;
    std::int16_t command() const override;
    std::uint16_t pulseMicroseconds() const override;

private:
    void writeAngle(std::uint16_t angleDegrees);

    IPwmOutput& output_;
    PositionalServoConfig config_;
    std::uint16_t angleDegrees_ = 0;
    std::uint16_t pulseUs_ = 0;
};
