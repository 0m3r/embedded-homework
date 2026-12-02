#pragma once

#include <cstdint>

#include "Core/Hardware/ILed.hpp"
#include "stm32f4xx_hal.h"

class Led final : public ILed {
public:
    Led(
        GPIO_TypeDef* port,
        std::uint16_t pin,
        bool activeHigh);

    bool init();
    void off();
    void on();
    void set(bool on) override;
    bool isOn() const override;

private:
    GPIO_TypeDef* const port_;
    const std::uint16_t pin_;
    const bool activeHigh_;
    bool on_ = false;
};
