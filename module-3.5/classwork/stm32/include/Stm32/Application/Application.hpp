#pragma once

#include "Core/Control/ServoController.hpp"
#include "Hardware/AnalogInput.hpp"
#include "Hardware/DebugLogger.hpp"
#include "Hardware/ServoTimer.hpp"
#include "Stm32/Config.hpp"

class Application {
public:
    void init();
    void update();

private:
    void logHeader();
    void logStatus();

    AnalogInput analogInput_{};
    ServoTimer servoTimer_{};
    Config::ActiveServo servo_{servoTimer_, Config::Servo};
    DebugLogger logger_{};
    ServoController controller_{
        analogInput_,
        servo_,
        Config::ServoController};
    std::uint32_t row_ = 0;
};

extern "C" void appInit();
extern "C" void appUpdate();
