#pragma once

#include "Core/Logging/ILogger.hpp"

class NullLogger final : public ILogger {
public:
    void log(const char*) override {}
};
