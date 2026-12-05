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
    static constexpr std::uint32_t QueueCapacity = 32;
    static constexpr std::uint32_t MessageSize = 96;

    mutable char queue_[QueueCapacity][MessageSize]{};
    mutable std::uint32_t head_ = 0;
    mutable std::uint32_t tail_ = 0;
    mutable std::uint32_t count_ = 0;
    mutable bool transmitting_ = false;
    UART_HandleTypeDef uart_{};
};
