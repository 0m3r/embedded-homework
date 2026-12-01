#pragma once

#include <cstdint>

#include "Core/Hardware/ILed.hpp"

class Led final : public ILed {
public:
    explicit Led(std::uint8_t pin);

    void init();
    void set(bool on) override;
    bool isOn() const override;

private:
    const std::uint8_t pin_;
    bool on_ = false;
};
