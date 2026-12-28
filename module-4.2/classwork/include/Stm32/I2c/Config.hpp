#pragma once

#include <cstddef>
#include <cstdint>

#include "Application/I2cScannerController.hpp"
#include "Hardware/I2cPort.hpp"
#include "Hardware/UartPort.hpp"

namespace Stm32I2cConfig {

inline const UartPortConfig Terminal{
    USART2,
    GPIOA,
    GPIO_PIN_2,
    GPIO_PIN_3,
    GPIO_AF7_USART2,
    USART2_IRQn,
    115'200,
    1};

inline const I2cPortConfig I2c{
    I2C1,
    GPIOB,
    GPIO_PIN_6,
    GPIO_PIN_7,
    GPIO_AF4_I2C1,
    I2C1_EV_IRQn,
    I2C1_ER_IRQn,
    100'000,
    2};

constexpr std::size_t UartRxBufferSize = 64;
constexpr std::size_t UartTxBufferSize = 256;

constexpr I2cScannerControllerConfig Scanner{
    0x08,
    0x77,
    20,
    "i2c-scan"};

}
