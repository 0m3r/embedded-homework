#pragma once

#include <cstdint>

#include "Core/Hardware/IPwmOutput.hpp"

class Motor {
public:
    explicit Motor(IPwmOutput& output);

    bool init();

    void setSpeed(
        std::uint16_t value,
        std::uint16_t maxValue);

    void stop();

    bool isRunning() const;

private:
    IPwmOutput& output_;
    bool running_ = false;
};
