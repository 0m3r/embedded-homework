#include "Application/EncoderUartServoController.hpp"

#include <cstdio>
#include <cstring>

EncoderUartServoController::EncoderUartServoController(
    IncrementalEncoder& encoder,
    IServo& servo,
    IByteStream& uart,
    const EncoderUartServoControllerConfig& config)
    : encoder_(encoder),
      servo_(servo),
      uart_(uart),
      config_(config),
      parser_(config.parser)
{
}

bool EncoderUartServoController::init()
{
    if (config_.degreesPerDetent <= 0 ||
        !uart_.init() ||
        !encoder_.init() ||
        !servo_.init() ||
        !parser_.init()) {
        return false;
    }

    if (!writeText(
            "\r\nSend angle 0-180 + Enter, or turn the encoder\r\n")) {
        return false;
    }
    logAngle();
    return true;
}

void EncoderUartServoController::update()
{
    uart_.update();
    handleUart();
    handleEncoder();
    uart_.update();
}

void EncoderUartServoController::handleUart()
{
    std::uint8_t byte = 0;
    while (uart_.read(byte)) {
        std::uint16_t value = 0;
        const auto event = parser_.push(byte, value);
        if (event == DecimalLineEvent::ValueReady) {
            if (value >
                static_cast<std::uint16_t>(
                    servo_.maximumCommand())) {
                writeText(
                    "OUT OF RANGE: use 0..180\r\n");
                continue;
            }
            encoder_.discardPendingCounts();
            if (servo_.setCommand(
                    static_cast<std::int16_t>(value))) {
                logAngle();
            }
        } else if (event == DecimalLineEvent::Invalid) {
            writeText("Invalid angle\r\n");
        }
    }
}

void EncoderUartServoController::handleEncoder()
{
    const auto detents = encoder_.update();
    if (detents == 0) {
        return;
    }

    const auto command =
        static_cast<std::int32_t>(servo_.command()) +
        detents * config_.degreesPerDetent;
    if (servo_.setCommand(
            static_cast<std::int16_t>(command))) {
        logAngle();
    }
}

void EncoderUartServoController::logAngle()
{
    char message[32] = {};
    std::snprintf(
        message,
        sizeof(message),
        "angle=%3d deg\r\n",
        servo_.command());
    writeText(message);
}

bool EncoderUartServoController::writeText(const char* text)
{
    return uart_.write(
        reinterpret_cast<const std::uint8_t*>(text),
        std::strlen(text));
}
