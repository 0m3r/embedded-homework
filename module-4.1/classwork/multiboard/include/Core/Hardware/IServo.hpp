#pragma once

#include <cstdint>

enum class ServoMode {
    Positional,
    ContinuousRotation
};

class IServo {
public:
    virtual ~IServo() = default;

    virtual bool init() = 0;
    virtual bool setCommand(std::int16_t command) = 0;
    virtual ServoMode mode() const = 0;
    virtual std::int16_t minimumCommand() const = 0;
    virtual std::int16_t maximumCommand() const = 0;
    virtual std::int16_t command() const = 0;
    virtual std::uint16_t pulseMicroseconds() const = 0;
};
