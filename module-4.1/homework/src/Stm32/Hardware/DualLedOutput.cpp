#include "Hardware/DualLedOutput.hpp"

DualLedOutput::DualLedOutput(const DualLedOutputConfig& config)
    : config_(config)
{
}

bool DualLedOutput::init()
{
    if (config_.externalPort != GPIOA ||
        config_.onboardPort != GPIOC) {
        return false;
    }

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;

    gpio.Pin = config_.externalPin;
    HAL_GPIO_Init(config_.externalPort, &gpio);
    gpio.Pin = config_.onboardPin;
    HAL_GPIO_Init(config_.onboardPort, &gpio);

    set(false);
    return true;
}

void DualLedOutput::set(bool on)
{
    HAL_GPIO_WritePin(
        config_.externalPort,
        config_.externalPin,
        on ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(
        config_.onboardPort,
        config_.onboardPin,
        on ? GPIO_PIN_RESET : GPIO_PIN_SET);
}
