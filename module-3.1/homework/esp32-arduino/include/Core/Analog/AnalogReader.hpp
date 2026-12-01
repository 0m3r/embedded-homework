#pragma once

#include <cstdint>

#include "Core/Analog/IAnalogInput.hpp"
#include "Core/Analog/MovingAverage.hpp"

struct AnalogReading {
    std::uint16_t raw;
    std::uint16_t averageRaw;
    std::uint16_t maxCode;
    std::uint32_t millivolts;
};

class AnalogReader {
public:
    static constexpr std::uint32_t AverageWindow = 16;

    explicit AnalogReader(IAnalogInput& input);

    bool read(AnalogReading& reading);

private:
    static std::uint32_t toMillivolts(
        std::uint16_t raw,
        std::uint16_t maxCode,
        std::uint32_t referenceMillivolts);

    IAnalogInput& input_;
    MovingAverage<AverageWindow> average_;
};
