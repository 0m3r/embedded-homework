#include "Hardware/UartPort.hpp"

UartPort* UartPort::active_ = nullptr;

UartPort::UartPort(
    const UartPortConfig& config,
    std::uint8_t* rxStorage,
    std::size_t rxCapacity,
    std::uint8_t* txStorage,
    std::size_t txCapacity)
    : config_(config),
      rxBuffer_(rxStorage, rxCapacity),
      txBuffer_(txStorage, txCapacity)
{
}

bool UartPort::init()
{
    if (active_ != nullptr ||
        config_.instance != USART2 ||
        config_.gpioPort != GPIOA ||
        config_.txPin != GPIO_PIN_2 ||
        config_.rxPin != GPIO_PIN_3 ||
        config_.baudRate == 0 ||
        !rxBuffer_.valid() ||
        !txBuffer_.valid()) {
        return false;
    }

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = config_.txPin | config_.rxPin;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_PULLUP;
    gpio.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    gpio.Alternate = config_.alternateFunction;
    HAL_GPIO_Init(config_.gpioPort, &gpio);

    uart_.Instance = config_.instance;
    uart_.Init.BaudRate = config_.baudRate;
    uart_.Init.WordLength = UART_WORDLENGTH_8B;
    uart_.Init.StopBits = UART_STOPBITS_1;
    uart_.Init.Parity = UART_PARITY_NONE;
    uart_.Init.Mode = UART_MODE_TX_RX;
    uart_.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    uart_.Init.OverSampling = UART_OVERSAMPLING_16;
    if (HAL_UART_Init(&uart_) != HAL_OK) {
        return false;
    }

    active_ = this;
    HAL_NVIC_SetPriority(
        config_.interrupt,
        config_.interruptPriority,
        0);
    HAL_NVIC_EnableIRQ(config_.interrupt);
    return startReceive();
}

bool UartPort::read(std::uint8_t& byte)
{
    return rxBuffer_.pop(byte);
}

bool UartPort::write(
    const std::uint8_t* data,
    std::size_t size)
{
    if (data == nullptr && size != 0) {
        return false;
    }

    bool acceptedAll = true;
    for (std::size_t index = 0; index < size; ++index) {
        if (!txBuffer_.push(data[index])) {
            acceptedAll = false;
            break;
        }
    }
    startTransmit();
    return acceptedAll;
}

void UartPort::update()
{
    startTransmit();
}

void UartPort::handleInterrupt()
{
    if (active_ != nullptr) {
        HAL_UART_IRQHandler(&active_->uart_);
    }
}

void UartPort::handleRxComplete(UART_HandleTypeDef* uart)
{
    if (active_ == nullptr || uart != &active_->uart_) {
        return;
    }

    if (!active_->rxBuffer_.push(active_->rxByte_)) {
        ++active_->droppedRxBytes_;
    }
    active_->startReceive();
}

void UartPort::handleTxComplete(UART_HandleTypeDef* uart)
{
    if (active_ != nullptr && uart == &active_->uart_) {
        active_->txBusy_ = false;
    }
}

void UartPort::handleError(UART_HandleTypeDef* uart)
{
    if (active_ == nullptr || uart != &active_->uart_) {
        return;
    }

    ++active_->uartErrors_;
    active_->startReceive();
}

bool UartPort::startReceive()
{
    return HAL_UART_Receive_IT(&uart_, &rxByte_, 1) == HAL_OK;
}

void UartPort::startTransmit()
{
    if (txBusy_ || !txBuffer_.pop(txByte_)) {
        return;
    }

    txBusy_ = true;
    if (HAL_UART_Transmit_IT(&uart_, &txByte_, 1) != HAL_OK) {
        txBusy_ = false;
    }
}

extern "C" void USART2_IRQHandler()
{
    UartPort::handleInterrupt();
}

extern "C" void HAL_UART_RxCpltCallback(UART_HandleTypeDef* uart)
{
    UartPort::handleRxComplete(uart);
}

extern "C" void HAL_UART_TxCpltCallback(UART_HandleTypeDef* uart)
{
    UartPort::handleTxComplete(uart);
}

extern "C" void HAL_UART_ErrorCallback(UART_HandleTypeDef* uart)
{
    UartPort::handleError(uart);
}
