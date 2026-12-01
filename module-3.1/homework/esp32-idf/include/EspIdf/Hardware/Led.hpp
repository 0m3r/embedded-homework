#pragma once

#include "Core/Hardware/ILed.hpp"
#include "driver/gpio.h"
#include "esp_err.h"

class Led final : public ILed {
public:
    explicit Led(gpio_num_t pin);

    esp_err_t init();
    void set(bool on) override;
    bool isOn() const override;

private:
    const gpio_num_t pin_;
    bool on_ = false;
};
