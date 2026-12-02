#pragma once

#include <cstdint>

#include "Core/Analog/AnalogReader.hpp"
#include "Core/Sensor/Ldr.hpp"
#include "Hardware/DebugLogger.hpp"
#include "Hardware/Led.hpp"
#include "Hardware/SamplingTimer.hpp"
#include "Hardware/AnalogInput.hpp"
#include "Stm32/Config.hpp"

class Application {
public:
    void init();
    void update();
private:
    void report();

    AnalogInput analogInput_{Config::ReferenceMillivolts};
    AnalogReader reader_{analogInput_};
    Ldr ldr_{
        reader_,
        Config::DarkThreshold,
        Config::LightThreshold,
        LdrDividerOrientation::BrighterIsHigher};
    Led led_{GPIOA, GPIO_PIN_1, true};
    SamplingTimer ldrTimer_{TIM2};
    SamplingTimer vrefTimer_{TIM5};
    DebugLogger logger_{};
    LdrReading latest_{};
    std::uint32_t lastReportMs_ = 0;
    std::uint32_t row_ = 0;
    bool hasReading_ = false;
};

extern "C" void appInit();
extern "C" void appUpdate();
