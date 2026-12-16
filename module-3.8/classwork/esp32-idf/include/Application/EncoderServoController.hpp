#pragma once

#include <cstdint>

#include "Core/Hardware/IServo.hpp"
#include "Core/Sensor/IEncoder.hpp"

struct EncoderServoControllerConfig {
    std::uint16_t degreesPerDetent;
};

struct EncoderServoControllerStatus {
    std::int32_t positionCounts = 0;
    std::int32_t positionDetents = 0;
    std::int32_t delta = 0;
    std::int16_t angleDegrees = 0;
    std::uint16_t pulseUs = 0;
};

class EncoderServoController {
public:
    EncoderServoController(
        IEncoder& encoder,
        IServo& servo,
        const EncoderServoControllerConfig& config);

    bool init();
    bool update();
    const EncoderServoControllerStatus& status() const;

private:
    std::int16_t angleFromDetents(std::int32_t detents) const;
    void updateStatus();

    IEncoder& encoder_;
    IServo& servo_;
    EncoderServoControllerConfig config_;
    EncoderServoControllerStatus status_{};
};
