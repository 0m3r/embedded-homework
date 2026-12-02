#pragma once

#include <cstdint>

namespace Config {
constexpr std::uint32_t ReferenceMillivolts = 3'300;
constexpr std::uint32_t SampleFrequencyHz = 50;
constexpr std::uint32_t VrefSampleFrequencyHz = 10;
constexpr std::uint32_t ReportPeriodMs = 500;
constexpr std::uint16_t DarkThreshold = 2'100;
constexpr std::uint16_t LightThreshold = 2'700;
}
