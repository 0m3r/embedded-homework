#include "EspIdf/Hardware/EncoderGpio.hpp"

namespace {
constexpr std::int8_t TransitionTable[16] = {
    0, -1, 1, 0,
    1, 0, 0, -1,
    -1, 0, 0, 1,
    0, 1, -1, 0};
}

EncoderGpio::EncoderGpio(const EncoderGpioConfig& config)
    : config_(config)
{
}

bool EncoderGpio::init()
{
    gpio_config_t gpio = {};
    gpio.pin_bit_mask =
        (1ULL << config_.pinA) |
        (1ULL << config_.pinB);
    gpio.mode = GPIO_MODE_INPUT;
    gpio.pull_up_en = GPIO_PULLUP_ENABLE;
    gpio.pull_down_en = GPIO_PULLDOWN_DISABLE;
    gpio.intr_type = GPIO_INTR_DISABLE;
    if (gpio_config(&gpio) != ESP_OK) {
        return false;
    }
    previousState_ = readState();
    return true;
}

std::int32_t EncoderGpio::readDelta()
{
    const auto state = readState();
    const auto transition =
        static_cast<std::uint8_t>((previousState_ << 2U) | state);
    previousState_ = state;
    return TransitionTable[transition];
}

std::uint8_t EncoderGpio::readState() const
{
    return static_cast<std::uint8_t>(
        (gpio_get_level(config_.pinA) != 0 ? 2U : 0U) |
        (gpio_get_level(config_.pinB) != 0 ? 1U : 0U));
}
