#pragma once

#include <cstdint>

#include "Core/Analog/IAnalogInput.hpp"

class AnalogInput final : public IAnalogInput {
public:
    AnalogInput(
        std::uint8_t pin,
        std::uint32_t referenceMillivolts);

    void init();
    bool read(std::uint16_t& raw) override;
    bool readCalibrated(
        std::uint16_t& raw,
        std::uint32_t& millivolts);
    std::uint16_t maxCode() const override;
    std::uint32_t referenceMillivolts() const override;

private:
    const std::uint8_t pin_;
    const std::uint32_t referenceMillivolts_;
};
