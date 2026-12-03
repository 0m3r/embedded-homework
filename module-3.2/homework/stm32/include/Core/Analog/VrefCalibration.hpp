#pragma once

#include <cstddef>
#include <cstdint>

#include "Core/Analog/MovingAverage.hpp"

template <std::size_t WindowSize>
class VrefCalibration {
public:
    VrefCalibration(
        std::uint16_t factoryRaw,
        std::uint32_t factoryMillivolts)
        : factoryRaw_(factoryRaw),
          factoryMillivolts_(factoryMillivolts),
          vddaMillivolts_(factoryMillivolts)
    {
    }

    bool update(std::uint16_t raw)
    {
        if (raw == 0) {
            return false;
        }

        averageRaw_ = average_.update(raw);
        vddaMillivolts_ =
            (static_cast<std::uint32_t>(factoryRaw_) *
             factoryMillivolts_ +
             averageRaw_ / 2U) /
            averageRaw_;
        return true;
    }

    std::uint16_t averageRaw() const
    {
        return averageRaw_;
    }

    std::uint32_t vddaMillivolts() const
    {
        return vddaMillivolts_;
    }

private:
    MovingAverage<WindowSize> average_{};
    const std::uint16_t factoryRaw_;
    const std::uint32_t factoryMillivolts_;
    volatile std::uint16_t averageRaw_ = 0;
    volatile std::uint32_t vddaMillivolts_;
};
