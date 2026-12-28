#pragma once

#include <cstdint>

#include "Core/Communication/II2cBus.hpp"
#include "stm32f4xx_hal.h"

struct I2cPortConfig {
    I2C_TypeDef* instance;
    GPIO_TypeDef* gpioPort;
    std::uint16_t clockPin;
    std::uint16_t dataPin;
    std::uint8_t alternateFunction;
    IRQn_Type eventInterrupt;
    IRQn_Type errorInterrupt;
    std::uint32_t clockSpeed;
    std::uint32_t interruptPriority;
};

class I2cPort final : public II2cBus {
public:
    explicit I2cPort(const I2cPortConfig& config);

    bool init() override;
    bool startAddressProbe(std::uint8_t address) override;
    I2cOperationStatus operationStatus() const override;
    bool reset() override;

    static void handleEventInterrupt();
    static void handleErrorInterrupt();
    static void handleTransmitComplete(I2C_HandleTypeDef* i2c);
    static void handleError(I2C_HandleTypeDef* i2c);

private:
    bool configurePeripheral();

    const I2cPortConfig config_;
    I2C_HandleTypeDef i2c_{};
    volatile I2cOperationStatus status_ =
        I2cOperationStatus::Idle;

    static I2cPort* active_;
};
