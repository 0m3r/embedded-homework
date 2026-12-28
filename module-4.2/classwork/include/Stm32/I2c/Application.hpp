#pragma once

#include <cstdint>

#include "Application/I2cScannerController.hpp"
#include "Hardware/I2cPort.hpp"
#include "Hardware/UartPort.hpp"
#include "Stm32/I2c/Config.hpp"

class Stm32I2cApplication {
public:
    void init();
    void update();

private:
    std::uint8_t rxStorage_[
        Stm32I2cConfig::UartRxBufferSize] = {};
    std::uint8_t txStorage_[
        Stm32I2cConfig::UartTxBufferSize] = {};
    UartPort terminal_{
        Stm32I2cConfig::Terminal,
        rxStorage_,
        Stm32I2cConfig::UartRxBufferSize,
        txStorage_,
        Stm32I2cConfig::UartTxBufferSize};
    I2cPort i2c_{Stm32I2cConfig::I2c};
    I2cScannerController scanner_{
        terminal_,
        i2c_,
        Stm32I2cConfig::Scanner};
};
