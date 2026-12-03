#pragma once

#include <cstdint>

#include "Core/Sensor/Potentiometer.hpp"
#include "Esp32/Hardware/AnalogInput.hpp"
#include "Esp32/Config.hpp"
#include "Esp32/Hardware/Logger.hpp"

class Application {
public:
    void init();
    void update();

private:
    void report(const PotentiometerReading& reading);

    AnalogInput analogInput_{
        Config::PotentiometerPin,
        Config::ManualFullScaleMillivolts};
    Potentiometer<8> potentiometer_{
        4'095,
        Config::ManualFullScaleMillivolts};
    Logger logger_{};
    std::uint32_t lastSampleMs_ = 0;
    std::uint32_t row_ = 0;
};
