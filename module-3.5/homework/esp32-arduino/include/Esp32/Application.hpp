#pragma once

#include <cstdint>

#include "Core/Control/ServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Sensor/Potentiometer.hpp"
#include "Esp32/Config.hpp"
#include "Esp32/Hardware/AnalogInput.hpp"
#include "Esp32/Hardware/LedcPwm.hpp"
#include "Esp32/Hardware/Logger.hpp"

class Application {
public:
    void init();
    void update();

private:
    void logHeader();
    void logStatus();

    AnalogInput analogInput_{
        Config::PotentiometerPin,
        Config::ReferenceMillivolts};
    Potentiometer<8> potentiometer_{
        Config::AdcMaximum,
        Config::ReferenceMillivolts};
    LedcPwm servoPwm_{Config::ServoPwm};
    Sg90 servo_{servoPwm_, Config::Servo};
    ServoController controller_{
        analogInput_,
        potentiometer_,
        servo_,
        Config::ServoController};
    Logger logger_{};
    std::uint32_t lastUpdateMs_ = 0;
    std::uint32_t loggedRows_ = 0;
    bool initialized_ = false;
};
