#pragma once

#include <cstdint>

#include "Core/Analog/AnalogReader.hpp"
#include "Core/Sensor/Ldr.hpp"
#include "Esp32/Hardware/AnalogInput.hpp"
#include "Esp32/Config.hpp"
#include "Esp32/Hardware/Led.hpp"
#include "Esp32/Hardware/Logger.hpp"

class Application {
public:
    void init();
    void update();

private:
    void apply(const LdrReading& reading);
    void report(const LdrReading& reading);

    AnalogInput analogInput_{
        Config::LdrPin,
        Config::ReferenceMillivolts};
    AnalogReader reader_{analogInput_};
    Ldr ldr_{
        reader_,
        Config::DarkThreshold,
        Config::LightThreshold,
        LdrDividerOrientation::BrighterIsHigher};
    Led led_{Config::LedPin};
    Logger logger_{};
    std::uint32_t lastSampleMs_ = 0;
    std::uint32_t lastReportMs_ = 0;
    bool hasReading_ = false;
    std::uint32_t row_ = 0;
};
