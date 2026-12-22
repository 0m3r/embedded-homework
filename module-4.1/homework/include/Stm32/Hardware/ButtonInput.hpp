#pragma once

#include <cstdint>

#include "Core/Hardware/IButtonInput.hpp"
#include "stm32f4xx_hal.h"

struct ButtonInputConfig {
    GPIO_TypeDef* port;
    std::uint16_t pin;
    std::uint32_t pull;
    bool activeHigh;
};

class ButtonInput final : public IButtonInput {
public:
    explicit ButtonInput(const ButtonInputConfig& config);

    bool init() override;
    bool isPressed() const override;

private:
    ButtonInputConfig config_;
};
