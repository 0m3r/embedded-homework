#include "Hardware/DebugLogger.hpp"

#include <cstdint>
#include <cstring>

#include "usb_device.h"
#include "usbd_cdc.h"
#include "usbd_cdc_if.h"

extern "C" USBD_HandleTypeDef hUsbDeviceFS;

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

    MX_USB_DEVICE_Init();
    return true;
}

void DebugLogger::log(const char* message)
{
    const auto length = static_cast<std::uint16_t>(std::strlen(message));
    HAL_UART_Transmit(
        &uart_,
        reinterpret_cast<std::uint8_t*>(const_cast<char*>(message)),
        length,
        20);

    if (count_ >= QueueCapacity) {
        return;
    }

    std::strncpy(queue_[head_], message, MessageSize - 1);
    queue_[head_][MessageSize - 1] = '\0';
    head_ = (head_ + 1) % QueueCapacity;
    ++count_;
}

void DebugLogger::update()
{
    if (hUsbDeviceFS.dev_state != USBD_STATE_CONFIGURED) {
        transmitting_ = false;
        return;
    }

    auto* cdc = static_cast<USBD_CDC_HandleTypeDef*>(hUsbDeviceFS.pClassData);

    if (transmitting_) {
        if (cdc == nullptr || cdc->TxState != 0) {
            return;
        }

        tail_ = (tail_ + 1) % QueueCapacity;
        --count_;
        transmitting_ = false;
    }

    if (count_ == 0) {
        return;
    }

    const auto length =
        static_cast<std::uint16_t>(std::strlen(queue_[tail_]));
    if (CDC_Transmit_FS(
            reinterpret_cast<std::uint8_t*>(queue_[tail_]),
            length) ==
        USBD_OK) {
        transmitting_ = true;
    }
}
