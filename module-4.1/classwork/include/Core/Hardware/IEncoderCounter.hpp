#pragma once

#include <cstdint>

class IEncoderCounter {
public:
    virtual ~IEncoderCounter() = default;

    virtual bool init() = 0;
    virtual std::int32_t readDelta() = 0;
};
