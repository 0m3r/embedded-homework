#include "Hardware/PwmTimer.hpp"

namespace {
constexpr std::uint32_t PwmSteps = 1'000;
}

PwmTimer::PwmTimer(const PwmTimerConfig& config)
    : config_(config)
{
    timer_.Instance = config_.instance;
}

bool PwmTimer::init()
{
    if (config_.frequencyHz == 0 ||
        !enableClocks()) {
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
    auto divider = clockHz /
                   (config_.frequencyHz * PwmSteps);
    if (divider == 0) {
        divider = 1;
    }
    const auto counterFrequencyHz = clockHz / divider;

    timer_.Init.Prescaler = divider - 1U;
    timer_.Init.CounterMode = TIM_COUNTERMODE_UP;
    timer_.Init.Period =
        counterFrequencyHz / config_.frequencyHz - 1U;
    timer_.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    timer_.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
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

    if (config_.triggerOnUpdate) {
        TIM_MasterConfigTypeDef master = {};
        master.MasterOutputTrigger = TIM_TRGO_UPDATE;
        master.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
        if (HAL_TIMEx_MasterConfigSynchronization(
                &timer_,
                &master) != HAL_OK) {
            return false;
        }
    }
    return start();
}

bool PwmTimer::start()
{
    return HAL_TIM_PWM_Start(&timer_, config_.channel) == HAL_OK;
}

void PwmTimer::setDuty(
    std::uint16_t value,
    std::uint16_t maxValue)
{
    if (maxValue == 0) {
        return;
    }
    if (value > maxValue) {
        value = maxValue;
    }

    const auto periodSteps = timer_.Init.Period + 1U;
    const auto compare = static_cast<std::uint32_t>(value) *
                         periodSteps / maxValue;
    __HAL_TIM_SET_COMPARE(&timer_, config_.channel, compare);
}

bool PwmTimer::enableClocks() const
{
    if (config_.port != GPIOA) {
        return false;
    }
    __HAL_RCC_GPIOA_CLK_ENABLE();

    if (timer_.Instance == TIM2) {
        __HAL_RCC_TIM2_CLK_ENABLE();
        return true;
    }
    if (timer_.Instance == TIM9) {
        __HAL_RCC_TIM9_CLK_ENABLE();
        return true;
    }
    return false;
}

std::uint32_t PwmTimer::timerClockHz() const
{
    RCC_ClkInitTypeDef clocks = {};
    std::uint32_t flashLatency = 0;
    HAL_RCC_GetClockConfig(&clocks, &flashLatency);

    if (timer_.Instance == TIM9) {
        auto clockHz = HAL_RCC_GetPCLK2Freq();
        if (clocks.APB2CLKDivider != RCC_HCLK_DIV1) {
            clockHz *= 2U;
        }
        return clockHz;
    }

    auto clockHz = HAL_RCC_GetPCLK1Freq();
    if (clocks.APB1CLKDivider != RCC_HCLK_DIV1) {
        clockHz *= 2U;
    }
    return clockHz;
}
