#pragma once

#include <cstdint>

namespace Config {
constexpr std::uint8_t LdrPin = 4;
constexpr std::uint8_t LedPin = 15;
constexpr std::uint32_t ReferenceMillivolts = 3'300;
constexpr std::uint16_t DarkThreshold = 2'700;
constexpr std::uint16_t LightThreshold = 3'100;
constexpr std::uint32_t SamplePeriodMs = 50;
constexpr std::uint32_t ReportPeriodMs = 500;
constexpr std::uint32_t SerialBaud = 115'200;
}
