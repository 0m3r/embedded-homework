#pragma once

#include <cstdint>

#include "Core/Analog/AnalogReader.hpp"
#include "Core/Sensor/Ldr.hpp"
#include "Hardware/DebugLogger.hpp"
#include "Hardware/Led.hpp"
#include "Hardware/Stm32AnalogInput.hpp"
#include "Platform/Board.hpp"
#include "Stm32/Config.hpp"

class Application {
public:
    void init();
    void update();
    void onAdcConversionComplete(ADC_HandleTypeDef* adc);

private:
    void report();

    Stm32AnalogInput analogInput_{
        Board::adc(),
        Config::ReferenceMillivolts};
    AnalogReader reader_{analogInput_};
    Ldr ldr_{
        reader_,
        Config::DarkThreshold,
        Config::LightThreshold,
        LdrDividerOrientation::BrighterIsHigher};
    Led led_{GPIOA, GPIO_PIN_1, true};
    DebugLogger logger_{Board::uart()};
    LdrReading latest_{};
    std::uint32_t lastReportMs_ = 0;
    std::uint32_t row_ = 0;
    bool hasReading_ = false;
};

extern "C" void appInit();
extern "C" void appUpdate();
extern "C" void appAdcConversionComplete(ADC_HandleTypeDef* adc);
