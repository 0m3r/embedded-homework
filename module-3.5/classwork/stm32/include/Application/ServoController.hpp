#pragma once

#include <cstdint>

#include "Core/Analog/IAnalogInput.hpp"
#include "Core/Hardware/IServo.hpp"
#include "Core/Sensor/Potentiometer.hpp"

struct ServoControllerConfig {
    std::uint16_t adcMin;
    std::uint16_t adcMax;
    std::uint32_t updatePeriodMs;
};

struct ServoControllerStatus {
    std::uint16_t raw;
    std::uint16_t averageRaw;
    ServoMode mode;
    std::int16_t command;
    std::uint16_t pulseUs;
};

class ServoController {
public:
    ServoController(
        IAnalogInput& analogInput,
        IServo& servo,
        const ServoControllerConfig& config);

    bool init(std::uint32_t now);
    bool update(std::uint32_t now);
    const ServoControllerStatus& status() const;

private:
    bool readAverage(std::uint16_t& average);
    std::int16_t commandFromAdc(std::uint16_t raw) const;

    static constexpr std::size_t AverageWindow = 8;
    IAnalogInput& analogInput_;
    IServo& servo_;
    ServoControllerConfig config_;
    ServoControllerStatus status_{};
    Potentiometer<AverageWindow> potentiometer_{};
    std::uint32_t previousUpdate_ = 0;
};
