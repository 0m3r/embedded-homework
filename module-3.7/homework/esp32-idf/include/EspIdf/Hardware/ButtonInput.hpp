#pragma once

#include "Core/Hardware/IButtonInput.hpp"
#include "driver/gpio.h"

struct ButtonInputConfig {
    gpio_num_t pin;
    bool activeLow;
};

class ButtonInput final : public IButtonInput {
public:
    explicit ButtonInput(const ButtonInputConfig& config);

    bool init() override;
    bool isPressed() const override;

private:
    const ButtonInputConfig config_;
};
