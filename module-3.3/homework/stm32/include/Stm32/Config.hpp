#pragma once

#include <cstdint>

#include "Hardware/PwmTimer.hpp"

namespace Config {
constexpr std::uint32_t ReferenceMillivolts = 3'300;
constexpr std::uint16_t AdcMaxCode = 4'095;
constexpr std::uint32_t VrefSampleFrequencyHz = 10;
constexpr std::uint32_t PrintEverySamples = 100;

inline const PwmTimerConfig LedPwm{
    TIM2,
    TIM_CHANNEL_2,
    GPIOA,
    GPIO_PIN_1,
    GPIO_AF1_TIM2,
    1'000,
    true};

inline const PwmTimerConfig MotorPwm{
    TIM9,
    TIM_CHANNEL_2,
    GPIOA,
    GPIO_PIN_3,
    GPIO_AF3_TIM9,
    20'000,
    false};
}
