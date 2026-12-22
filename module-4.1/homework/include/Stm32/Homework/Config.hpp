#pragma once

#include <cstddef>

#include "Application/UartRemoteLedController.hpp"
#include "Hardware/ButtonInput.hpp"
#include "Hardware/DualLedOutput.hpp"
#include "Hardware/UartPort.hpp"

namespace Stm32HomeworkConfig {

inline const ButtonInputConfig Button{
    GPIOB,
    GPIO_PIN_8,
    GPIO_PULLUP,
    false};

inline const DualLedOutputConfig Leds{
    GPIOA,
    GPIO_PIN_0,
    GPIOC,
    GPIO_PIN_13};

inline const UartPortConfig Uart{
    USART2,
    GPIOA,
    GPIO_PIN_2,
    GPIO_PIN_3,
    GPIO_AF7_USART2,
    USART2_IRQn,
    115'200,
    1};

constexpr std::uint32_t ButtonDebounceMs = 30;
constexpr std::size_t UartRxBufferSize = 16;
constexpr std::size_t UartTxBufferSize = 16;
constexpr UartRemoteLedControllerConfig Controller{'T'};

}
