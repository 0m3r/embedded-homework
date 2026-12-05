#pragma once

#include <cstdint>

#include "Core/Hardware/Motor.hpp"
#include "Core/Hardware/PwmLed.hpp"
#include "Core/Sensor/Potentiometer.hpp"
#include "Hardware/AnalogInput.hpp"
#include "Hardware/DebugLogger.hpp"
#include "Hardware/PwmTimer.hpp"
#include "Hardware/SamplingTimer.hpp"
#include "Stm32/Config.hpp"

class Application {
public:
    void init();
    void update();
private:
    void report(const PotentiometerReading& reading);

    AnalogInput analogInput_{};
    Potentiometer<8> potentiometer_{
        Config::AdcMaxCode,
        Config::ReferenceMillivolts};
    PwmTimer ledPwm_{Config::LedPwm};
    PwmTimer motorPwm_{Config::MotorPwm};
    PwmLed led_{ledPwm_};
    Motor motor_{motorPwm_};
    SamplingTimer vrefTimer_{TIM5};
    DebugLogger logger_{};
    std::uint32_t sampleCount_ = 0;
    std::uint32_t row_ = 0;
};

extern "C" void appInit();
extern "C" void appUpdate();
