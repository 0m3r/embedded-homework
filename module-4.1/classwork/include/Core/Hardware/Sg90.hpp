#pragma once

#include "Core/Hardware/IPwmOutput.hpp"
#include "Core/Hardware/IServo.hpp"
#include "Core/Hardware/PositionalServo.hpp"

struct Sg90Config {
    std::uint16_t minimumPulseUs;
    std::uint16_t maximumPulseUs;
    std::uint16_t deadbandDegrees;
};

class Sg90 final : public IServo {
public:
    Sg90(IPwmOutput& output, const Sg90Config& config);

    bool init() override;
    bool setCommand(std::int16_t angleDegrees) override;
    ServoMode mode() const override;
    std::int16_t minimumCommand() const override;
    std::int16_t maximumCommand() const override;
    std::int16_t command() const override;
    std::uint16_t pulseMicroseconds() const override;

private:
    static constexpr std::uint16_t MaximumAngleDegrees = 180;
    static constexpr std::uint16_t PeriodUs = 20'000;

    PositionalServo servo_;
};
