#pragma once

#include <cstdint>

#include "Core/Hardware/ILed.hpp"
#include "Core/Hardware/IPwmOutput.hpp"

class PwmLed final : public ILed {
public:
    explicit PwmLed(IPwmOutput& output);

    bool init();

    void setBrightness(
        std::uint16_t value,
        std::uint16_t maxValue);

    void set(bool on) override;

    bool isOn() const override;

private:
    IPwmOutput& output_;
    bool on_ = false;
};
