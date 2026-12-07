#pragma once

#include "Core/Logging/ILogger.hpp"

class Logger final : public ILogger {
public:
    explicit Logger(const char* tag);

    void log(const char* message) override;

private:
    const char* const tag_;
};
