#pragma once

#include "Core/Hardware/IPwmOutput.hpp"
#include "Core/Hardware/IServo.hpp"

struct ContinuousServoConfig {
    std::uint16_t minimumPulseUs;
    std::uint16_t neutralPulseUs;
    std::uint16_t maximumPulseUs;
    std::uint16_t deadbandPermille;
    std::uint16_t periodUs;
};

class ContinuousServo final : public IServo {
public:
    ContinuousServo(
        IPwmOutput& output,
        const ContinuousServoConfig& config);

    bool init() override;
    bool setCommand(std::int16_t speedPermille) override;
    ServoMode mode() const override;
    std::int16_t minimumCommand() const override;
    std::int16_t maximumCommand() const override;
    std::int16_t command() const override;
    std::uint16_t pulseMicroseconds() const override;

private:
    void writeSpeed(std::int16_t speedPermille);

    IPwmOutput& output_;
    ContinuousServoConfig config_;
    std::int16_t speedPermille_ = 0;
    std::uint16_t pulseUs_ = 0;
};
