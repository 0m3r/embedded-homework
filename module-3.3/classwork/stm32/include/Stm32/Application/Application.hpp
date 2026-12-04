#pragma once

#include <cstdint>

#include "Core/Sensor/Potentiometer.hpp"
#include "Hardware/AnalogInput.hpp"
#include "Hardware/DebugLogger.hpp"
#include "Hardware/PwmLed.hpp"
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
    SamplingTimer inputTimer_{TIM2};
    PwmLed pwmLed_{};
    DebugLogger logger_{};
    std::uint32_t row_ = 0;
};

extern "C" void appInit();
extern "C" void appUpdate();
