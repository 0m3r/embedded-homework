#include "Core/Analog/AnalogReader.hpp"

AnalogReader::AnalogReader(IAnalogInput& input)
    : input_(input)
{
}

bool AnalogReader::read(AnalogReading& reading)
{
    std::uint16_t raw = 0;
    if (!input_.read(raw)) {
        return false;
    }

    const auto averageRaw = average_.update(raw);
    reading = {
        raw,
        averageRaw,
        input_.maxCode(),
        toMillivolts(
            averageRaw,
            input_.maxCode(),
            input_.referenceMillivolts())};
    return true;
}

std::uint32_t AnalogReader::toMillivolts(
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
