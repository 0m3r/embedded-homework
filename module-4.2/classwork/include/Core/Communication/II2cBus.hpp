#pragma once

#include <cstdint>

enum class I2cOperationStatus {
    Idle,
    Busy,
    Succeeded,
    Failed
};

class II2cBus {
public:
    virtual ~II2cBus() = default;

    virtual bool init() = 0;
    virtual bool startAddressProbe(std::uint8_t address) = 0;
    virtual I2cOperationStatus operationStatus() const = 0;
    virtual bool reset() = 0;
};
