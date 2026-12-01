#pragma once

#include <cstdint>

#include "Core/Analog/AnalogReader.hpp"
#include "Core/Sensor/Ldr.hpp"
#include "EspIdf/Hardware/AdcOneshot.hpp"
#include "EspIdf/Config.hpp"
#include "EspIdf/Hardware/Led.hpp"
#include "EspIdf/Hardware/Logger.hpp"
#include "esp_err.h"

class Application {
public:
    esp_err_t init();
    [[noreturn]] void run();

private:
    void apply(const LdrReading& reading);
    void report(const LdrReading& reading);

    AdcOneshot analogInput_{
        Config::LdrChannel,
        Config::ReferenceMillivolts};
    AnalogReader reader_{analogInput_};
    Led led_{Config::LedPin};
    Logger logger_{"LDR"};
    Ldr ldr_{
        reader_,
        Config::DarkThreshold,
        Config::LightThreshold,
        LdrDividerOrientation::BrighterIsHigher};
    bool hasReading_ = false;
    std::uint32_t elapsedSinceReportMs_ = Config::ReportPeriodMs;
    std::uint32_t row_ = 0;
};
