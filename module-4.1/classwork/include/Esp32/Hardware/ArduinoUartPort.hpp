#pragma once

#include <cstdint>

#include <Arduino.h>

#include "Core/Communication/IByteStream.hpp"

struct ArduinoUartPortConfig {
    std::uint8_t port;
    std::int8_t txPin;
    std::int8_t rxPin;
    std::uint32_t baudRate;
};

class ArduinoUartPort final : public IByteStream {
public:
    explicit ArduinoUartPort(
        const ArduinoUartPortConfig& config);

    bool init() override;
    bool read(std::uint8_t& byte) override;
    bool write(
        const std::uint8_t* data,
        std::size_t size) override;
    void update() override;

private:
    const ArduinoUartPortConfig config_;
    HardwareSerial serial_;
};
