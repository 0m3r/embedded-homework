#include "Esp32/Hardware/ArduinoUartPort.hpp"

ArduinoUartPort::ArduinoUartPort(
    const ArduinoUartPortConfig& config)
    : config_(config),
      serial_(config.port)
{
}

bool ArduinoUartPort::init()
{
    if (config_.port == 0 ||
        config_.txPin < 0 ||
        config_.rxPin < 0 ||
        config_.txPin == config_.rxPin ||
        config_.baudRate == 0) {
        return false;
    }

    serial_.begin(
        config_.baudRate,
        SERIAL_8N1,
        config_.rxPin,
        config_.txPin);
    return true;
}

bool ArduinoUartPort::read(std::uint8_t& byte)
{
    if (serial_.available() <= 0) {
        return false;
    }

    const auto value = serial_.read();
    if (value < 0) {
        return false;
    }
    byte = static_cast<std::uint8_t>(value);
    return true;
}

bool ArduinoUartPort::write(
    const std::uint8_t* data,
    std::size_t size)
{
    if (data == nullptr && size != 0) {
        return false;
    }
    return serial_.write(data, size) == size;
}

void ArduinoUartPort::update()
{
}
