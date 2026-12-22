#pragma once

#include <cstddef>
#include <cstdint>

#include "Application/EncoderUartServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Hardware/EncoderTimer.hpp"
#include "Hardware/PwmTimer.hpp"
#include "Hardware/UartPort.hpp"

namespace UartLessonConfig {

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

inline const UartPortConfig Uart{
    USART2,
    GPIOA,
    GPIO_PIN_2,
    GPIO_PIN_3,
    GPIO_AF7_USART2,
    USART2_IRQn,
    115'200,
    1};

constexpr Sg90Config Servo{
    500,
    2'400,
    1};

constexpr std::uint16_t EncoderCountsPerDetent = 4;
constexpr std::int16_t EncoderDegreesPerDetent = 5;
constexpr std::size_t UartRxBufferSize = 128;
constexpr std::size_t UartTxBufferSize = 128;

constexpr EncoderUartServoControllerConfig Controller{
    EncoderDegreesPerDetent,
    {3}};

}
