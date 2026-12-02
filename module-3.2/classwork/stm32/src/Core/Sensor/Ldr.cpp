#include "Core/Sensor/Ldr.hpp"

Ldr::Ldr(
    AnalogReader& reader,
    std::uint16_t darkThreshold,
    std::uint16_t lightThreshold,
    LdrDividerOrientation orientation)
    : reader_(reader),
      darkThreshold_(darkThreshold),
      lightThreshold_(lightThreshold),
      orientation_(orientation)
{
}

bool Ldr::update(LdrReading& reading)
{
    AnalogReading analog = {};
    if (!reader_.read(analog)) {
        return false;
    }

    const auto lightLevel = normalize(analog);
    const bool previousDark = dark_;

    if (!dark_ && lightLevel < darkThreshold_) {
        dark_ = true;
    } else if (dark_ && lightLevel > lightThreshold_) {
        dark_ = false;
    }

    const auto lightPercent = analog.maxCode == 0
        ? 0U
        : static_cast<std::uint32_t>(lightLevel) * 100U / analog.maxCode;

    reading = {
        analog,
        lightLevel,
        lightPercent,
        dark_,
        dark_ != previousDark};
    return true;
}

bool Ldr::isDark() const
{
    return dark_;
}

std::uint16_t Ldr::normalize(const AnalogReading& reading) const
{
    if (orientation_ == LdrDividerOrientation::BrighterIsHigher) {
        return reading.averageRaw;
    }

    return reading.maxCode - reading.averageRaw;
}
