#pragma once

#include <cstdint>

#include "Core/Control/ServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Sensor/Potentiometer.hpp"
#include "EspIdf/Config.hpp"
#include "EspIdf/Hardware/AnalogInput.hpp"
#include "EspIdf/Hardware/LedcPwm.hpp"
#include "EspIdf/Hardware/Logger.hpp"
#include "esp_err.h"
#include "esp_timer.h"

class Application {
public:
    esp_err_t init();

private:
    static void onTick(void* context);
    void update();
    void logHeader();
    void logStatus();

    AnalogInput analogInput_{
        Config::PotentiometerChannel,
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
    Logger logger_{"SERVO"};
    esp_timer_handle_t updateTimer_ = nullptr;
    std::uint32_t loggedRows_ = 0;
};
