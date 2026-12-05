#pragma once

#include <cstdint>

#include "Core/Hardware/IPwmOutput.hpp"

class Motor {
public:
    explicit Motor(IPwmOutput& output)
        : output_(output)
    {
    }

    bool init()
    {
        return output_.init();
    }

    void setSpeed(
        std::uint16_t value,
        std::uint16_t maxValue)
    {
        output_.setDuty(value, maxValue);
        running_ = value != 0 && maxValue != 0;
    }

    void stop()
    {
        output_.setDuty(0, 1);
        running_ = false;
    }

    bool isRunning() const
    {
        return running_;
    }

private:
    IPwmOutput& output_;
    bool running_ = false;
};
