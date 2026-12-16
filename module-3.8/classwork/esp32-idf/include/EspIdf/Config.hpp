#pragma once

#include <cstdint>

#include "Application/EncoderServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Sensor/IncrementalEncoder.hpp"
#include "EspIdf/Hardware/LedcPwm.hpp"
#include "EspIdf/Hardware/PcntEncoder.hpp"

namespace Config {

constexpr gpio_num_t EncoderClockPin = GPIO_NUM_4;
constexpr gpio_num_t EncoderDataPin = GPIO_NUM_5;
constexpr gpio_num_t ServoPin = GPIO_NUM_18;

constexpr PcntEncoderConfig EncoderCounter{
    EncoderClockPin,
    EncoderDataPin,
    -32'768,
    32'767,
    10'000,
    false};

constexpr LedcPwmConfig ServoPwm{
    LEDC_TIMER_0,
    LEDC_CHANNEL_0,
    ServoPin,
    50,
    LEDC_TIMER_14_BIT};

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

constexpr std::uint32_t UpdatePeriodMs = 10;
constexpr std::uint32_t HeaderRepeatRows = 20;

}
