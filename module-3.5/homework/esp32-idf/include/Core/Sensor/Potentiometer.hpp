#pragma once

#include <cstddef>
#include <cstdint>

#include "Core/Analog/AdcMath.hpp"
#include "Core/Analog/MovingAverage.hpp"

struct PotentiometerReading {
    std::uint16_t raw;
    std::uint16_t averageRaw;
    std::uint32_t manualMillivolts;
    std::uint32_t calibratedMillivolts;
    std::uint32_t errorHundredthsPercent;
};

template <std::size_t WindowSize>
class Potentiometer {
public:
    Potentiometer(
        std::uint16_t maxCode,
        std::uint32_t manualFullScaleMillivolts)
        : maxCode_(maxCode),
          manualFullScaleMillivolts_(manualFullScaleMillivolts)
    {
    }

    PotentiometerReading update(
        std::uint16_t raw,
        std::uint16_t calibratedMillivolts)
    {
        const auto averageRaw = updateRaw(raw);
        const auto averageCalibrated =
            calibratedAverage_.update(calibratedMillivolts);
        const auto manualMillivolts = AdcMath::rawToMillivolts(
            averageRaw,
            maxCode_,
            manualFullScaleMillivolts_);

        return {
            raw,
            averageRaw,
            manualMillivolts,
            averageCalibrated,
            AdcMath::errorHundredthsPercent(
                manualMillivolts,
                averageCalibrated)};
    }

    std::uint16_t updateRaw(std::uint16_t raw)
    {
        return rawAverage_.update(raw);
    }

private:
    const std::uint16_t maxCode_;
    const std::uint32_t manualFullScaleMillivolts_;
    MovingAverage<WindowSize> rawAverage_{};
    MovingAverage<WindowSize> calibratedAverage_{};
};
