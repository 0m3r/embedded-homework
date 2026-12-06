#pragma once

#include <cstdint>

#include "Core/Hardware/Motor.hpp"
#include "Core/Hardware/PwmLed.hpp"
#include "Core/Sensor/Potentiometer.hpp"
#include "EspIdf/Config.hpp"
#include "EspIdf/Hardware/AnalogInput.hpp"
#include "EspIdf/Hardware/LedcPwm.hpp"
#include "EspIdf/Hardware/Logger.hpp"
#include "esp_err.h"

class Application {
public:
    esp_err_t init();
    [[noreturn]] void run();

private:
    void report(const PotentiometerReading& reading);

    AnalogInput analogInput_{
        Config::PotentiometerChannel,
        Config::ManualFullScaleMillivolts};
    Potentiometer<8> potentiometer_{
        Config::AdcMaxCode,
        Config::ManualFullScaleMillivolts};
    LedcPwm ledPwm_{Config::LedPwm};
    LedcPwm motorPwm_{Config::MotorPwm};
    PwmLed led_{ledPwm_};
    Motor motor_{motorPwm_};
    Logger logger_{"PWM"};
    std::uint32_t row_ = 0;
};
