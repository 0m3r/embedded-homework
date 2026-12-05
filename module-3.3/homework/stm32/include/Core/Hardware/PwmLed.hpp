#pragma once

#include <cstdint>

#include "Core/Hardware/ILed.hpp"
#include "Core/Hardware/IPwmOutput.hpp"

class PwmLed final : public ILed {
public:
    explicit PwmLed(IPwmOutput& output)
        : output_(output)
    {
    }

    bool init()
    {
        return output_.init();
    }

    void setBrightness(
        std::uint16_t value,
        std::uint16_t maxValue)
    {
        output_.setDuty(value, maxValue);
        on_ = value != 0 && maxValue != 0;
    }

    void set(bool on) override
    {
        output_.setDuty(on ? 1U : 0U, 1U);
        on_ = on;
    }

    bool isOn() const override
    {
        return on_;
    }

private:
    IPwmOutput& output_;
    bool on_ = false;
};
