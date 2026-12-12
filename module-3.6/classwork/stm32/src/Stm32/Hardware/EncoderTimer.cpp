#include "Hardware/EncoderTimer.hpp"

EncoderTimer::EncoderTimer(const EncoderTimerConfig& config)
    : config_(config)
{
    timer_.Instance = config_.instance;
}

bool EncoderTimer::init()
{
    if (config_.inputFilter > 15 || !enableClocks()) {
        return false;
    }

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = config_.channel1Pin | config_.channel2Pin;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_PULLUP;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    gpio.Alternate = config_.alternate;
    HAL_GPIO_Init(config_.port, &gpio);

    timer_.Init.Prescaler = 0;
    timer_.Init.CounterMode = TIM_COUNTERMODE_UP;
    timer_.Init.Period = 0xFFFF;
    timer_.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    timer_.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    TIM_Encoder_InitTypeDef encoder = {};
    encoder.EncoderMode = TIM_ENCODERMODE_TI12;
    encoder.IC1Polarity = TIM_ICPOLARITY_RISING;
    encoder.IC1Selection = TIM_ICSELECTION_DIRECTTI;
    encoder.IC1Prescaler = TIM_ICPSC_DIV1;
    encoder.IC1Filter = config_.inputFilter;
    encoder.IC2Polarity = TIM_ICPOLARITY_RISING;
    encoder.IC2Selection = TIM_ICSELECTION_DIRECTTI;
    encoder.IC2Prescaler = TIM_ICPSC_DIV1;
    encoder.IC2Filter = config_.inputFilter;

    if (HAL_TIM_Encoder_Init(&timer_, &encoder) != HAL_OK ||
        HAL_TIM_Encoder_Start(&timer_, TIM_CHANNEL_ALL) != HAL_OK) {
        return false;
    }

    lastCounter_ = static_cast<std::uint16_t>(
        __HAL_TIM_GET_COUNTER(&timer_));
    return true;
}

std::int32_t EncoderTimer::readDelta()
{
    const auto counter = static_cast<std::uint16_t>(
        __HAL_TIM_GET_COUNTER(&timer_));
    const auto delta = static_cast<std::int16_t>(
        counter - lastCounter_);
    lastCounter_ = counter;
    return delta;
}

bool EncoderTimer::enableClocks() const
{
    if (config_.port != GPIOB || timer_.Instance != TIM4) {
        return false;
    }

    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_TIM4_CLK_ENABLE();
    return true;
}
