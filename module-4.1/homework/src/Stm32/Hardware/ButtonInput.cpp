#include "Hardware/ButtonInput.hpp"

ButtonInput::ButtonInput(const ButtonInputConfig& config)
    : config_(config)
{
}

bool ButtonInput::init()
{
    if (config_.port != GPIOB) {
        return false;
    }
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = config_.pin;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = config_.pull;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(config_.port, &gpio);
    return true;
}

bool ButtonInput::isPressed() const
{
    const bool high =
        HAL_GPIO_ReadPin(config_.port, config_.pin) ==
        GPIO_PIN_SET;
    return config_.activeHigh ? high : !high;
}
