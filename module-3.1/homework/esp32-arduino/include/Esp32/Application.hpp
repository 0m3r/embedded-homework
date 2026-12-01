#pragma once

#include <cstdint>

#include "Core/Analog/AnalogReader.hpp"
#include "Core/Sensor/Ldr.hpp"
#include "Esp32/AnalogInput.hpp"
#include "Esp32/Config.hpp"
#include "Esp32/Led.hpp"

class Application {
public:
    void init();
    void update();

private:
    void apply(const LdrReading& reading);
    void report(const LdrReading& reading) const;

    AnalogInput input_{
        Config::LdrPin,
        Config::ReferenceMillivolts};
    AnalogReader reader_{input_};
    Ldr ldr_{
        reader_,
        Config::DarkThreshold,
        Config::LightThreshold,
        LdrDividerOrientation::BrighterIsHigher};
    Led led_{Config::LedPin};
    std::uint32_t lastSampleMs_ = 0;
    std::uint32_t lastReportMs_ = 0;
    bool hasReading_ = false;
    LdrReading latest_{};
};
