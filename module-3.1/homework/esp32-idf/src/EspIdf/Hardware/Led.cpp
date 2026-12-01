#include "EspIdf/Hardware/Led.hpp"

Led::Led(gpio_num_t pin)
    : pin_(pin)
{
}

esp_err_t Led::init()
{
    gpio_config_t config = {};
    config.pin_bit_mask = 1ULL << pin_;
    config.mode = GPIO_MODE_OUTPUT;
    config.pull_up_en = GPIO_PULLUP_DISABLE;
    config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    config.intr_type = GPIO_INTR_DISABLE;

    const auto result = gpio_config(&config);
    if (result == ESP_OK) {
        set(false);
    }
    return result;
}

void Led::set(bool on)
{
    on_ = on;
    gpio_set_level(pin_, on ? 1 : 0);
}

bool Led::isOn() const
{
    return on_;
}
