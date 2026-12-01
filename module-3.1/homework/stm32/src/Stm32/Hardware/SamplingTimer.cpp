#include "Hardware/SamplingTimer.hpp"

bool SamplingTimer::init(std::uint32_t frequencyHz)
{
    if (frequencyHz == 0) {
        return false;
    }

    __HAL_RCC_TIM2_CLK_ENABLE();

    const auto timerClockHz = HAL_RCC_GetPCLK1Freq() * 2U;
    constexpr std::uint32_t CounterFrequencyHz = 10'000;

    timer_.Instance = TIM2;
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
