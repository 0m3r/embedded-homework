#pragma once

#include <cstdint>

#include "Core/Analog/IAnalogInput.hpp"
#include "Core/Hardware/IServo.hpp"
#include "Core/Sensor/Potentiometer.hpp"

struct ServoControllerConfig {
    std::uint16_t adcMin;
    std::uint16_t adcMax;
    std::uint16_t potentiometerTravelDegrees;
};

struct ServoControllerStatus {
    std::uint16_t raw = 0;
    std::uint16_t averageRaw = 0;
    std::uint16_t potentiometerAngleDegrees = 0;
    ServoMode mode = ServoMode::Positional;
    std::int16_t command = 0;
    std::uint16_t pulseUs = 0;
};

class ServoController {
public:
    ServoController(
        IAnalogInput& analogInput,
        Potentiometer<8>& potentiometer,
        IServo& servo,
        const ServoControllerConfig& config);

    bool init();
    bool update();
    const ServoControllerStatus& status() const;

private:
    std::int16_t commandFromAdc(std::uint16_t raw) const;
    std::uint16_t angleFromAdc(std::uint16_t raw) const;

    IAnalogInput& analogInput_;
    Potentiometer<8>& potentiometer_;
    IServo& servo_;
    ServoControllerConfig config_;
    ServoControllerStatus status_{};
};
