#include "EspIdf/Hardware/ButtonInput.hpp"

ButtonInput::ButtonInput(const ButtonInputConfig& config)
    : config_(config)
{
}

bool ButtonInput::init()
{
    gpio_config_t gpio = {};
    gpio.pin_bit_mask = 1ULL << config_.pin;
    gpio.mode = GPIO_MODE_INPUT;
    gpio.pull_up_en =
        config_.activeLow ? GPIO_PULLUP_ENABLE : GPIO_PULLUP_DISABLE;
    gpio.pull_down_en =
        config_.activeLow ? GPIO_PULLDOWN_DISABLE : GPIO_PULLDOWN_ENABLE;
    gpio.intr_type = GPIO_INTR_DISABLE;
    return gpio_config(&gpio) == ESP_OK;
}

bool ButtonInput::isPressed() const
{
    const auto high = gpio_get_level(config_.pin) != 0;
    return config_.activeLow ? !high : high;
}
