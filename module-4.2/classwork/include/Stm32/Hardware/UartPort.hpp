#pragma once

#include <cstddef>
#include <cstdint>

#include "Core/Communication/ByteRingBuffer.hpp"
#include "Core/Communication/IByteStream.hpp"
#include "stm32f4xx_hal.h"

struct UartPortConfig {
    USART_TypeDef* instance;
    GPIO_TypeDef* gpioPort;
    std::uint16_t txPin;
    std::uint16_t rxPin;
    std::uint8_t alternateFunction;
    IRQn_Type interrupt;
    std::uint32_t baudRate;
    std::uint32_t interruptPriority;
};

class UartPort final : public IByteStream {
public:
    UartPort(
        const UartPortConfig& config,
        std::uint8_t* rxStorage,
        std::size_t rxCapacity,
        std::uint8_t* txStorage,
        std::size_t txCapacity);

    bool init() override;
    bool read(std::uint8_t& byte) override;
    bool write(
        const std::uint8_t* data,
        std::size_t size) override;
    void update() override;

    static void handleInterrupt();
    static void handleRxComplete(UART_HandleTypeDef* uart);
    static void handleTxComplete(UART_HandleTypeDef* uart);
    static void handleError(UART_HandleTypeDef* uart);

private:
    bool startReceive();
    void startTransmit();

    const UartPortConfig config_;
    ByteRingBuffer rxBuffer_;
    ByteRingBuffer txBuffer_;
    UART_HandleTypeDef uart_{};
    std::uint8_t rxByte_ = 0;
    std::uint8_t txByte_ = 0;
    volatile bool txBusy_ = false;
    volatile std::uint32_t droppedRxBytes_ = 0;
    volatile std::uint32_t uartErrors_ = 0;

    static UartPort* active_;
};
