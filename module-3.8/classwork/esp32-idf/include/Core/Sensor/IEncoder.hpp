#pragma once

#include <cstdint>

class IEncoder {
public:
    virtual ~IEncoder() = default;

    virtual bool init() = 0;
    virtual bool update() = 0;
    virtual std::int32_t positionCounts() const = 0;
    virtual std::int32_t positionDetents() const = 0;
    virtual std::int32_t delta() const = 0;
};
