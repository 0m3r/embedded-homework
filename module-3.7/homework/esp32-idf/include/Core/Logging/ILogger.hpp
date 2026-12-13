#pragma once

class ILogger {
public:
    virtual ~ILogger() = default;

    virtual void log(const char* message) = 0;
};
