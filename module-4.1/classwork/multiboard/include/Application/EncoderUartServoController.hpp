#pragma once

#include <cstdint>

#include "Core/Communication/DecimalLineParser.hpp"
#include "Core/Communication/IByteStream.hpp"
#include "Core/Hardware/IServo.hpp"
#include "Core/Sensor/IncrementalEncoder.hpp"

struct EncoderUartServoControllerConfig {
    std::int16_t degreesPerDetent;
    DecimalLineParserConfig parser;
};

class EncoderUartServoController {
public:
    EncoderUartServoController(
        IncrementalEncoder& encoder,
        IServo& servo,
        IByteStream& uart,
        const EncoderUartServoControllerConfig& config);

    bool init();
    void update();

private:
    void handleUart();
    void handleEncoder();
    void logAngle();
    bool writeText(const char* text);

    IncrementalEncoder& encoder_;
    IServo& servo_;
    IByteStream& uart_;
    const EncoderUartServoControllerConfig config_;
    DecimalLineParser parser_;
};
