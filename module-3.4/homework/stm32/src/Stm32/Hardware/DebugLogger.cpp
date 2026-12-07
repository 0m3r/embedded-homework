#include "Hardware/DebugLogger.hpp"

#include <cstdint>
#include <cstring>

bool DebugLogger::init()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_2;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_PULLUP;
    gpio.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    gpio.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &gpio);

    uart_.Instance = USART2;
    uart_.Init.BaudRate = 115'200;
    uart_.Init.WordLength = UART_WORDLENGTH_8B;
    uart_.Init.StopBits = UART_STOPBITS_1;
    uart_.Init.Parity = UART_PARITY_NONE;
    uart_.Init.Mode = UART_MODE_TX;
    uart_.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    uart_.Init.OverSampling = UART_OVERSAMPLING_16;
    if (HAL_UART_Init(&uart_) != HAL_OK) {
        return false;
    }
    return true;
}

void DebugLogger::log(const char* message)
{
    const auto length = static_cast<std::uint16_t>(std::strlen(message));
    HAL_UART_Transmit(
        &uart_,
        reinterpret_cast<std::uint8_t*>(const_cast<char*>(message)),
        length,
        HAL_MAX_DELAY);
}

void DebugLogger::update()
{
}
