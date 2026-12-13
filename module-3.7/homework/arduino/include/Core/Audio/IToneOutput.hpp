#pragma once

#include <cstdint>

class IToneOutput {
public:
    virtual ~IToneOutput() = default;

    virtual bool init() = 0;
    virtual void setFrequency(std::uint32_t frequencyHz) = 0;
    virtual void stop() = 0;
};
