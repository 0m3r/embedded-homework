#include "Esp32/Hardware/EncoderGpio.hpp"

#include <Arduino.h>

namespace {
constexpr std::int8_t TransitionTable[16] = {
    0, -1, 1, 0,
    1, 0, 0, -1,
    -1, 0, 0, 1,
    0, 1, -1, 0};
}

EncoderGpio::EncoderGpio(const EncoderGpioConfig& config)
    : config_(config)
{
}

bool EncoderGpio::init()
{
    pinMode(config_.pinA, INPUT_PULLUP);
    pinMode(config_.pinB, INPUT_PULLUP);
    previousState_ = readState();
    return true;
}

std::int32_t EncoderGpio::readDelta()
{
    const auto state = readState();
    const auto transition =
        static_cast<std::uint8_t>((previousState_ << 2U) | state);
    previousState_ = state;
    return TransitionTable[transition];
}

std::uint8_t EncoderGpio::readState() const
{
    return static_cast<std::uint8_t>(
        (digitalRead(config_.pinA) == HIGH ? 2U : 0U) |
        (digitalRead(config_.pinB) == HIGH ? 1U : 0U));
}
