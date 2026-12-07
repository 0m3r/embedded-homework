#include "Hardware/ToneTimer.hpp"

ToneTimer::ToneTimer(const ToneTimerConfig& config)
    : config_(config)
{
    timer_.Instance = config_.instance;
}

bool ToneTimer::init()
{
    if (config_.counterFrequencyHz == 0 || !enableClocks()) {
        return false;
    }

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = config_.pin;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = config_.alternate;
    HAL_GPIO_Init(config_.port, &gpio);

    const auto clockHz = timerClockHz();
    const auto divider = clockHz / config_.counterFrequencyHz;
    if (divider == 0) {
        return false;
    }
    actualCounterFrequencyHz_ = clockHz / divider;

    timer_.Init.Prescaler = divider - 1U;
    timer_.Init.CounterMode = TIM_COUNTERMODE_UP;
    timer_.Init.Period = actualCounterFrequencyHz_ / 1'000U - 1U;
    timer_.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    timer_.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    if (HAL_TIM_PWM_Init(&timer_) != HAL_OK) {
        return false;
    }

    TIM_OC_InitTypeDef output = {};
    output.OCMode = TIM_OCMODE_PWM1;
    output.Pulse = 0;
    output.OCPolarity = TIM_OCPOLARITY_HIGH;
    output.OCFastMode = TIM_OCFAST_DISABLE;
    if (HAL_TIM_PWM_ConfigChannel(
            &timer_,
            &output,
            config_.channel) != HAL_OK) {
        return false;
    }

    return HAL_TIM_PWM_Start(
               &timer_,
               config_.channel) == HAL_OK;
}

void ToneTimer::setFrequency(std::uint32_t frequencyHz)
{
    if (frequencyHz == 0 ||
        frequencyHz > actualCounterFrequencyHz_ / 2U) {
        stop();
        return;
    }

    const auto periodSteps =
        (actualCounterFrequencyHz_ + frequencyHz / 2U) /
        frequencyHz;
    if (periodSteps < 2U) {
        stop();
        return;
    }

    __HAL_TIM_SET_AUTORELOAD(&timer_, periodSteps - 1U);
    __HAL_TIM_SET_COMPARE(
        &timer_,
        config_.channel,
        periodSteps / 2U);
    __HAL_TIM_SET_COUNTER(&timer_, 0);
    timer_.Instance->EGR = TIM_EGR_UG;
}

void ToneTimer::stop()
{
    __HAL_TIM_SET_COMPARE(&timer_, config_.channel, 0);
}

bool ToneTimer::enableClocks() const
{
    if (config_.port != GPIOA || timer_.Instance != TIM2) {
        return false;
    }

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_TIM2_CLK_ENABLE();
    return true;
}

std::uint32_t ToneTimer::timerClockHz() const
{
    RCC_ClkInitTypeDef clocks = {};
    std::uint32_t flashLatency = 0;
    HAL_RCC_GetClockConfig(&clocks, &flashLatency);

    auto clockHz = HAL_RCC_GetPCLK1Freq();
    if (clocks.APB1CLKDivider != RCC_HCLK_DIV1) {
        clockHz *= 2U;
    }
    return clockHz;
}
