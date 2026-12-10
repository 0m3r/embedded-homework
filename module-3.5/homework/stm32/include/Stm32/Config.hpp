#pragma once

#include "Core/Control/ServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Hardware/PwmTimer.hpp"

namespace Config {

inline const PwmTimerConfig ServoTimer{
    TIM2,
    TIM_CHANNEL_2,
    GPIOA,
    GPIO_PIN_1,
    GPIO_AF1_TIM2,
    50,
    1'000'000,
    true};

constexpr Sg90Config Servo{
    500,
    2'400,
    1};

constexpr ServoControllerConfig ServoController{
    0,
    4'095,
    270};

constexpr std::uint16_t AdcMaximum = 4'095;
constexpr std::uint32_t PotentiometerFullScaleMillivolts = 3'300;
constexpr std::uint32_t HeaderRepeatRows = 20;

}
