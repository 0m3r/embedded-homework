#include "Hardware/SamplingTimer.hpp"

SamplingTimer::SamplingTimer(TIM_TypeDef* instance)
    : instance_(instance)
{
}

bool SamplingTimer::init(std::uint32_t frequencyHz)
{
    if (frequencyHz == 0 ||
        (instance_ != TIM2 && instance_ != TIM5)) {
        return false;
    }

    if (instance_ == TIM2) {
        __HAL_RCC_TIM2_CLK_ENABLE();
    } else {
        __HAL_RCC_TIM5_CLK_ENABLE();
    }

    RCC_ClkInitTypeDef clocks = {};
    std::uint32_t flashLatency = 0;
    HAL_RCC_GetClockConfig(&clocks, &flashLatency);

    auto timerClockHz = HAL_RCC_GetPCLK1Freq();
    if (clocks.APB1CLKDivider != RCC_HCLK_DIV1) {
        timerClockHz *= 2U;
    }
    constexpr std::uint32_t CounterFrequencyHz = 10'000;

    timer_.Instance = instance_;
    timer_.Init.Prescaler = timerClockHz / CounterFrequencyHz - 1U;
    timer_.Init.CounterMode = TIM_COUNTERMODE_UP;
    timer_.Init.Period = CounterFrequencyHz / frequencyHz - 1U;
    timer_.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    timer_.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&timer_) != HAL_OK) {
        return false;
    }

    TIM_MasterConfigTypeDef master = {};
    master.MasterOutputTrigger = TIM_TRGO_UPDATE;
    master.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&timer_, &master) != HAL_OK) {
        return false;
    }

    __HAL_TIM_CLEAR_FLAG(&timer_, TIM_FLAG_UPDATE);
    return true;
}

bool SamplingTimer::start()
{
    __HAL_TIM_SET_COUNTER(&timer_, 0);
    __HAL_TIM_CLEAR_FLAG(&timer_, TIM_FLAG_UPDATE);
    return HAL_TIM_Base_Start(&timer_) == HAL_OK;
}
