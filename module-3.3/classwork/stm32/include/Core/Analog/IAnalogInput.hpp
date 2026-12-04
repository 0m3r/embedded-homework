#pragma once

#include <cstdint>

class IAnalogInput {
public:
    virtual ~IAnalogInput() = default;

    virtual bool read(std::uint16_t& raw) = 0;
    virtual std::uint16_t maxCode() const = 0;
    virtual std::uint32_t referenceMillivolts() const = 0;
};
