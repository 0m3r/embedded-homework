#pragma once

#include <cstdint>

#include "Core/Logging/ILogger.hpp"
#include "stm32f4xx_hal.h"

class DebugLogger final : public ILogger {
public:
    bool init();
    void log(const char* message) override;
    void update();

private:
    UART_HandleTypeDef uart_{};
};
