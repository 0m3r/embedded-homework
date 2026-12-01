#pragma once

#include <cstdint>

#include "Core/Analog/AnalogReader.hpp"
#include "Core/Sensor/Ldr.hpp"
#include "EspIdf/AdcOneshot.hpp"
#include "EspIdf/Config.hpp"
#include "EspIdf/Led.hpp"
#include "esp_err.h"

class Application {
public:
    esp_err_t init();
    [[noreturn]] void run();

private:
    void apply(const LdrReading& reading);
    void report(const LdrReading& reading) const;

    AdcOneshot adc_{
        Config::LdrChannel,
        Config::ReferenceMillivolts};
    AnalogReader reader_{adc_};
    Led led_{Config::LedPin};
    Ldr ldr_{
        reader_,
        Config::DarkThreshold,
        Config::LightThreshold,
        LdrDividerOrientation::BrighterIsHigher};
    bool hasReading_ = false;
    std::uint32_t elapsedSinceReportMs_ = Config::ReportPeriodMs;
};
