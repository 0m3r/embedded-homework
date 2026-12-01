#pragma once

#include <cstdint>

#include "Core/Analog/AnalogReader.hpp"

enum class LdrDividerOrientation {
    BrighterIsHigher,
    BrighterIsLower,
};

struct LdrReading {
    AnalogReading analog;
    std::uint16_t lightLevel;
    std::uint32_t lightPercent;
    bool dark;
    bool stateChanged;
};

class Ldr {
public:
    Ldr(
        AnalogReader& reader,
        std::uint16_t darkThreshold,
        std::uint16_t lightThreshold,
        LdrDividerOrientation orientation);

    bool update(LdrReading& reading);
    bool isDark() const;

private:
    std::uint16_t normalize(const AnalogReading& reading) const;

    AnalogReader& reader_;
    const std::uint16_t darkThreshold_;
    const std::uint16_t lightThreshold_;
    const LdrDividerOrientation orientation_;
    bool dark_ = false;
};
