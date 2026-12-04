#include "Hardware/PwmLed.hpp"

namespace {
constexpr std::uint32_t CounterFrequencyHz = 1'000'000;
}

bool PwmLed::init(std::uint32_t frequencyHz)
{
    if (frequencyHz == 0 || frequencyHz > CounterFrequencyHz) {
        return false;
    }

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_TIM5_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_1;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = GPIO_AF2_TIM5;
    HAL_GPIO_Init(GPIOA, &gpio);

    RCC_ClkInitTypeDef clocks = {};
    std::uint32_t flashLatency = 0;
    HAL_RCC_GetClockConfig(&clocks, &flashLatency);

    auto timerClockHz = HAL_RCC_GetPCLK1Freq();
    if (clocks.APB1CLKDivider != RCC_HCLK_DIV1) {
        timerClockHz *= 2U;
    }

    timer_.Instance = TIM5;
    timer_.Init.Prescaler = timerClockHz / CounterFrequencyHz - 1U;
    timer_.Init.CounterMode = TIM_COUNTERMODE_UP;
    timer_.Init.Period = CounterFrequencyHz / frequencyHz - 1U;
    timer_.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    timer_.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_PWM_Init(&timer_) != HAL_OK) {
        return false;
    }

    TIM_OC_InitTypeDef channel = {};
    channel.OCMode = TIM_OCMODE_PWM1;
    channel.Pulse = 0;
    channel.OCPolarity = TIM_OCPOLARITY_HIGH;
    channel.OCFastMode = TIM_OCFAST_DISABLE;
    if (HAL_TIM_PWM_ConfigChannel(&timer_, &channel, TIM_CHANNEL_2) != HAL_OK) {
        return false;
    }

    TIM_MasterConfigTypeDef master = {};
    master.MasterOutputTrigger = TIM_TRGO_UPDATE;
    master.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    return HAL_TIMEx_MasterConfigSynchronization(&timer_, &master) == HAL_OK;
}

bool PwmLed::start()
{
    return HAL_TIM_PWM_Start(&timer_, TIM_CHANNEL_2) == HAL_OK;
}

void PwmLed::setDuty(std::uint16_t value, std::uint16_t maxValue)
{
    if (maxValue == 0) {
        return;
    }

    const auto periodSteps = timer_.Init.Period + 1U;
    const auto compare = static_cast<std::uint32_t>(value) *
                         periodSteps / maxValue;
    __HAL_TIM_SET_COMPARE(&timer_, TIM_CHANNEL_2, compare);
}
