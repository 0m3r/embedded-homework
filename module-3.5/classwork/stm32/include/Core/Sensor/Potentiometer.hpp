#pragma once

#include <cstddef>
#include <cstdint>

#include "Core/Analog/MovingAverage.hpp"

struct PotentiometerReading {
    std::uint16_t raw;
    std::uint16_t averageRaw;
};

template <std::size_t WindowSize>
class Potentiometer {
public:
    PotentiometerReading update(std::uint16_t raw)
    {
        return {raw, average_.update(raw)};
    }

private:
    MovingAverage<WindowSize> average_{};
};
