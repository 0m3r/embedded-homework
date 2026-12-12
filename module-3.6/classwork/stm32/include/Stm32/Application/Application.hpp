#pragma once

#include <cstdint>

#include "Application/EncoderServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Sensor/IncrementalEncoder.hpp"
#include "Hardware/DebugLogger.hpp"
#include "Hardware/EncoderTimer.hpp"
#include "Hardware/PwmTimer.hpp"
#include "Stm32/Config.hpp"

class Application {
public:
    void init();
    void update();

private:
    void logHeader();
    void logStatus();

    EncoderTimer encoderTimer_{Config::EncoderTimer};
    IncrementalEncoder encoder_{encoderTimer_, Config::Encoder};
    PwmTimer servoTimer_{Config::ServoTimer};
    Sg90 servo_{servoTimer_, Config::Servo};
    EncoderServoController controller_{
        encoder_,
        servo_,
        Config::EncoderServoController};
    DebugLogger logger_{};
    std::uint32_t loggedRows_ = 0;
};

extern "C" void appInit();
extern "C" void appUpdate();
