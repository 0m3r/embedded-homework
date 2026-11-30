#pragma once

#include <cstdint>

#include "Core/Analog/AnalogReader.hpp"
#include "Hardware/DebugLogger.hpp"
#include "Hardware/Stm32AnalogInput.hpp"
#include "Platform/Board.hpp"
#include "Stm32/Config.hpp"

class Application {
public:
    void init();
    void update();

private:
    void report();

    Stm32AnalogInput analogInput_{
        Board::adc(),
        Config::ReferenceMillivolts};
    AnalogReader reader_{analogInput_};
    DebugLogger logger_{Board::uart()};
    AnalogReading latest_{};
    std::uint32_t lastSampleMs_ = 0;
    std::uint32_t lastReportMs_ = 0;
    std::uint32_t row_ = 0;
    bool hasReading_ = false;
};

extern "C" void appInit();
extern "C" void appUpdate();
