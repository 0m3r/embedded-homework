#pragma once

#include <cstdint>

class AdcMath {
public:
    static std::uint32_t rawToMillivolts(
        std::uint16_t raw,
        std::uint16_t maxCode,
        std::uint32_t referenceMillivolts)
    {
        if (maxCode == 0) {
            return 0;
        }

        const auto scaled =
            static_cast<std::uint32_t>(raw) * referenceMillivolts;
        return (scaled + maxCode / 2U) / maxCode;
    }

    static std::uint32_t errorHundredthsPercent(
        std::uint32_t manualMillivolts,
        std::uint32_t calibratedMillivolts)
    {
        if (calibratedMillivolts == 0) {
            return 0;
        }

        const auto difference =
            manualMillivolts > calibratedMillivolts
                ? manualMillivolts - calibratedMillivolts
                : calibratedMillivolts - manualMillivolts;

        return (difference * 10'000U + calibratedMillivolts / 2U) /
            calibratedMillivolts;
    }
};
