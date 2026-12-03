#pragma once

#include <cstdint>

#include "Core/Sensor/Potentiometer.hpp"
#include "EspIdf/Hardware/AdcOneshot.hpp"
#include "EspIdf/Config.hpp"
#include "EspIdf/Hardware/Logger.hpp"
#include "esp_err.h"

class Application {
public:
    esp_err_t init();
    [[noreturn]] void run();

private:
    void report(const PotentiometerReading& reading);

    AdcOneshot analogInput_{
        Config::PotentiometerChannel,
        Config::ManualFullScaleMillivolts};
    Potentiometer<8> potentiometer_{
        Config::AdcMaxCode,
        Config::ManualFullScaleMillivolts};
    Logger logger_{"ADC"};
    std::uint32_t row_ = 0;
};
