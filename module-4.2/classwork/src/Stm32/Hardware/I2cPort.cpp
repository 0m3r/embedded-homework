#include "Hardware/I2cPort.hpp"

namespace {
bool enableGpioClock(GPIO_TypeDef* port)
{
    if (port == GPIOA) {
        __HAL_RCC_GPIOA_CLK_ENABLE();
    } else if (port == GPIOB) {
        __HAL_RCC_GPIOB_CLK_ENABLE();
    } else if (port == GPIOC) {
        __HAL_RCC_GPIOC_CLK_ENABLE();
    } else {
        return false;
    }
    return true;
}

bool enableI2cClock(I2C_TypeDef* instance)
{
    if (instance == I2C1) {
        __HAL_RCC_I2C1_CLK_ENABLE();
    } else if (instance == I2C2) {
        __HAL_RCC_I2C2_CLK_ENABLE();
    } else if (instance == I2C3) {
        __HAL_RCC_I2C3_CLK_ENABLE();
    } else {
        return false;
    }
    return true;
}

bool interruptsMatch(const I2cPortConfig& config)
{
    return
        (config.instance == I2C1 &&
         config.eventInterrupt == I2C1_EV_IRQn &&
         config.errorInterrupt == I2C1_ER_IRQn) ||
        (config.instance == I2C2 &&
         config.eventInterrupt == I2C2_EV_IRQn &&
         config.errorInterrupt == I2C2_ER_IRQn) ||
        (config.instance == I2C3 &&
         config.eventInterrupt == I2C3_EV_IRQn &&
         config.errorInterrupt == I2C3_ER_IRQn);
}

bool isSinglePin(std::uint16_t pin)
{
    return pin != 0 && (pin & (pin - 1U)) == 0;
}
}

I2cPort* I2cPort::active_ = nullptr;

I2cPort::I2cPort(const I2cPortConfig& config)
    : config_(config)
{
}

bool I2cPort::init()
{
    if (active_ != nullptr ||
        !isSinglePin(config_.clockPin) ||
        !isSinglePin(config_.dataPin) ||
        config_.clockPin == config_.dataPin ||
        config_.clockSpeed == 0 ||
        !interruptsMatch(config_) ||
        !enableGpioClock(config_.gpioPort) ||
        !enableI2cClock(config_.instance)) {
        return false;
    }

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = config_.clockPin | config_.dataPin;
    gpio.Mode = GPIO_MODE_AF_OD;
    gpio.Pull = GPIO_PULLUP;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = config_.alternateFunction;
    HAL_GPIO_Init(config_.gpioPort, &gpio);

    if (!configurePeripheral()) {
        return false;
    }

    active_ = this;
    HAL_NVIC_SetPriority(
        config_.eventInterrupt,
        config_.interruptPriority,
        0);
    HAL_NVIC_EnableIRQ(config_.eventInterrupt);
    HAL_NVIC_SetPriority(
        config_.errorInterrupt,
        config_.interruptPriority,
        0);
    HAL_NVIC_EnableIRQ(config_.errorInterrupt);
    status_ = I2cOperationStatus::Idle;
    return true;
}

bool I2cPort::startAddressProbe(std::uint8_t address)
{
    if (status_ == I2cOperationStatus::Busy ||
        address > 0x7F) {
        return false;
    }

    status_ = I2cOperationStatus::Busy;
    if (HAL_I2C_Master_Transmit_IT(
            &i2c_,
            static_cast<std::uint16_t>(address << 1),
            nullptr,
            0) != HAL_OK) {
        status_ = I2cOperationStatus::Failed;
        return false;
    }
    return true;
}

I2cOperationStatus I2cPort::operationStatus() const
{
    return status_;
}

bool I2cPort::reset()
{
    status_ = I2cOperationStatus::Idle;
    if (HAL_I2C_DeInit(&i2c_) != HAL_OK) {
        return false;
    }
    return configurePeripheral();
}

bool I2cPort::configurePeripheral()
{
    i2c_ = {};
    i2c_.Instance = config_.instance;
    i2c_.Init.ClockSpeed = config_.clockSpeed;
    i2c_.Init.DutyCycle = I2C_DUTYCYCLE_2;
    i2c_.Init.OwnAddress1 = 0;
    i2c_.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    i2c_.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    i2c_.Init.OwnAddress2 = 0;
    i2c_.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    i2c_.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
    return HAL_I2C_Init(&i2c_) == HAL_OK;
}

void I2cPort::handleEventInterrupt()
{
    if (active_ != nullptr) {
        HAL_I2C_EV_IRQHandler(&active_->i2c_);
    }
}

void I2cPort::handleErrorInterrupt()
{
    if (active_ != nullptr) {
        HAL_I2C_ER_IRQHandler(&active_->i2c_);
    }
}

void I2cPort::handleTransmitComplete(I2C_HandleTypeDef* i2c)
{
    if (active_ != nullptr && i2c == &active_->i2c_) {
        active_->status_ = I2cOperationStatus::Succeeded;
    }
}

void I2cPort::handleError(I2C_HandleTypeDef* i2c)
{
    if (active_ != nullptr && i2c == &active_->i2c_) {
        active_->status_ = I2cOperationStatus::Failed;
    }
}

extern "C" void I2C1_EV_IRQHandler()
{
    I2cPort::handleEventInterrupt();
}

extern "C" void I2C1_ER_IRQHandler()
{
    I2cPort::handleErrorInterrupt();
}

extern "C" void I2C2_EV_IRQHandler()
{
    I2cPort::handleEventInterrupt();
}

extern "C" void I2C2_ER_IRQHandler()
{
    I2cPort::handleErrorInterrupt();
}

extern "C" void I2C3_EV_IRQHandler()
{
    I2cPort::handleEventInterrupt();
}

extern "C" void I2C3_ER_IRQHandler()
{
    I2cPort::handleErrorInterrupt();
}

extern "C" void HAL_I2C_MasterTxCpltCallback(
    I2C_HandleTypeDef* i2c)
{
    I2cPort::handleTransmitComplete(i2c);
}

extern "C" void HAL_I2C_ErrorCallback(
    I2C_HandleTypeDef* i2c)
{
    I2cPort::handleError(i2c);
}
