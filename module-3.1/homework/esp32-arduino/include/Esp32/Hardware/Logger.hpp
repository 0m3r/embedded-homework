#pragma once

#include "Core/Logging/ILogger.hpp"

class Logger final : public ILogger {
public:
    void log(const char* message) override;
};
