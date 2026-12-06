#pragma once

#include <cstdint>

class IPwmOutput {
public:
    virtual ~IPwmOutput() = default;

    virtual bool init() = 0;
    virtual void setDuty(
        std::uint16_t value,
        std::uint16_t maxValue) = 0;
};
