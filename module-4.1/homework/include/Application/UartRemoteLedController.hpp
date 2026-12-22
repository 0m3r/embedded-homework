#pragma once

#include <cstdint>

#include "Core/Communication/IByteStream.hpp"
#include "Core/Hardware/ILedOutput.hpp"
#include "Core/Input/DebouncedButton.hpp"
#include "Core/Logging/ILogger.hpp"

struct UartRemoteLedControllerConfig {
    std::uint8_t toggleCommand;
};

class UartRemoteLedController {
public:
    UartRemoteLedController(
        DebouncedButton& button,
        ILedOutput& leds,
        IByteStream& uart,
        ILogger& logger,
        const UartRemoteLedControllerConfig& config);

    bool init(std::uint32_t nowMs);
    void update(std::uint32_t nowMs);

private:
    DebouncedButton& button_;
    ILedOutput& leds_;
    IByteStream& uart_;
    ILogger& logger_;
    const UartRemoteLedControllerConfig config_;
    bool ledOn_ = false;
    bool commandPending_ = false;
};
