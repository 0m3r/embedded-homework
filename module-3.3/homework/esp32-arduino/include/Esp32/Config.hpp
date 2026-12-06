#pragma once

#include <cstdint>

#include "Esp32/Hardware/LedcPwm.hpp"

namespace Config {
constexpr std::uint8_t PotentiometerPin = 4;
constexpr std::uint16_t AdcMaxCode = 4'095;
constexpr std::uint32_t ManualFullScaleMillivolts = 3'300;
constexpr std::uint32_t NominalVrefMillivolts = 1'100;
constexpr std::uint32_t AttenuationDecibels = 11;
constexpr std::uint32_t SamplePeriodMs = 100;
constexpr std::uint32_t SerialBaud = 115'200;

inline const LedcPwmConfig LedPwm{
    5,
    0,
    1'000,
    10};

inline const LedcPwmConfig MotorPwm{
    15,
    1,
    20'000,
    10};
}
