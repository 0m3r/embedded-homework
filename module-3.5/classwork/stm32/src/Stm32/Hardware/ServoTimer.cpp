#include "Hardware/ServoTimer.hpp"

namespace {
constexpr std::uint32_t TimerTickHz = 1'000'000;
constexpr std::uint32_t PeriodUs = 20'000;
}

bool ServoTimer::init()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_TIM2_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_1;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = GPIO_AF1_TIM2;
    HAL_GPIO_Init(GPIOA, &gpio);

    const auto clockHz = timerClockHz();
    if (clockHz < TimerTickHz || clockHz % TimerTickHz != 0) {
        return false;
    }

    timer_.Instance = TIM2;
    timer_.Init.Prescaler = clockHz / TimerTickHz - 1U;
    timer_.Init.CounterMode = TIM_COUNTERMODE_UP;
    timer_.Init.Period = PeriodUs - 1U;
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
            TIM_CHANNEL_2) != HAL_OK) {
        return false;
    }

    return HAL_TIM_PWM_Start(&timer_, TIM_CHANNEL_2) == HAL_OK;
}

void ServoTimer::setDuty(
    std::uint16_t value,
    std::uint16_t maxValue)
{
    if (maxValue == 0) {
        return;
    }
    if (value > maxValue) {
        value = maxValue;
    }

    const auto periodTicks = timer_.Init.Period + 1U;
    const auto compare =
        static_cast<std::uint32_t>(value) * periodTicks / maxValue;
    __HAL_TIM_SET_COMPARE(&timer_, TIM_CHANNEL_2, compare);
}

std::uint32_t ServoTimer::timerClockHz() const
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
