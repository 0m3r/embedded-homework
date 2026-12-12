#pragma once

#include "Application/EncoderServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Sensor/IncrementalEncoder.hpp"
#include "Hardware/EncoderTimer.hpp"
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

inline const EncoderTimerConfig EncoderTimer{
    TIM4,
    GPIOB,
    GPIO_PIN_6,
    GPIO_PIN_7,
    GPIO_AF2_TIM4,
    15};

constexpr Sg90Config Servo{
    500,
    2'400,
    1};

constexpr std::uint16_t EncoderCountsPerDetent = 4;
constexpr std::uint16_t EncoderDegreesPerDetent = 5;
constexpr std::int32_t EncoderMaximumCount =
    (180 / EncoderDegreesPerDetent) * EncoderCountsPerDetent;

constexpr IncrementalEncoderConfig Encoder{
    EncoderCountsPerDetent,
    0,
    EncoderMaximumCount,
    EncoderMaximumCount / 2};

constexpr EncoderServoControllerConfig EncoderServoController{
    EncoderDegreesPerDetent};

constexpr std::uint32_t HeaderRepeatRows = 20;

}
