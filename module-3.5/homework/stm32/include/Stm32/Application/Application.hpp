#pragma once

#include <cstdint>

#include "Core/Control/ServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Sensor/Potentiometer.hpp"
#include "Hardware/AnalogInput.hpp"
#include "Hardware/DebugLogger.hpp"
#include "Hardware/PwmTimer.hpp"
#include "Stm32/Config.hpp"

class Application {
public:
    void init();
    void update();

private:
    void logHeader();
    void logStatus();

    AnalogInput analogInput_{};
    Potentiometer<8> potentiometer_{
        Config::AdcMaximum,
        Config::PotentiometerFullScaleMillivolts};
    PwmTimer servoTimer_{Config::ServoTimer};
    Sg90 servo_{servoTimer_, Config::Servo};
    ServoController controller_{
        analogInput_,
        potentiometer_,
        servo_,
        Config::ServoController};
    DebugLogger logger_{};
    std::uint32_t loggedRows_ = 0;
};

extern "C" void appInit();
extern "C" void appUpdate();
