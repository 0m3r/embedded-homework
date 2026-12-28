#pragma once

#include <cstddef>
#include <cstdint>

#include "Core/Communication/IByteStream.hpp"
#include "Core/Communication/II2cBus.hpp"

struct I2cScannerControllerConfig {
    std::uint8_t firstAddress;
    std::uint8_t lastAddress;
    std::uint32_t probeTimeoutMs;
    const char* scanCommand;
};

class I2cScannerController {
public:
    I2cScannerController(
        IByteStream& terminal,
        II2cBus& i2c,
        const I2cScannerControllerConfig& config);

    bool init(std::uint32_t nowMs);
    void update(std::uint32_t nowMs);

private:
    static constexpr std::size_t CommandCapacity = 32;

    void processInput();
    void processByte(std::uint8_t byte);
    void processCommand();
    void startScan();
    void updateScan(std::uint32_t nowMs);
    void finishProbe(bool acknowledged);
    void finishScan();
    void writeText(const char* text);
    void writeAddress(std::uint8_t address);
    void writeDecimal(std::uint8_t value);

    IByteStream& terminal_;
    II2cBus& i2c_;
    const I2cScannerControllerConfig config_;
    char command_[CommandCapacity] = {};
    std::size_t commandLength_ = 0;
    std::uint8_t address_ = 0;
    std::uint8_t foundCount_ = 0;
    std::uint32_t probeStartedMs_ = 0;
    bool scanning_ = false;
    bool probeActive_ = false;
};
