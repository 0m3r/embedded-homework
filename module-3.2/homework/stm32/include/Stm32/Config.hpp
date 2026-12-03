#pragma once

#include <cstdint>

namespace Config {
constexpr std::uint32_t ReferenceMillivolts = 3'300;
constexpr std::uint16_t AdcMaxCode = 4'095;
constexpr std::uint32_t SampleFrequencyHz = 10;
constexpr std::uint32_t VrefSampleFrequencyHz = 10;
}
