#pragma once

#include <cstdint>

namespace Config {
constexpr std::uint8_t PotentiometerPin = 4;
constexpr std::uint32_t ManualFullScaleMillivolts = 3'300;
constexpr std::uint32_t NominalVrefMillivolts = 1'100;
constexpr std::uint32_t AttenuationDecibels = 11;
constexpr std::uint32_t SamplePeriodMs = 100;
constexpr std::uint32_t SerialBaud = 115'200;
}
