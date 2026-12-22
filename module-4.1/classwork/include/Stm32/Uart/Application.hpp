#pragma once

#include <cstdint>

#include "Application/EncoderUartServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Sensor/IncrementalEncoder.hpp"
#include "Hardware/EncoderTimer.hpp"
#include "Hardware/PwmTimer.hpp"
#include "Hardware/UartPort.hpp"
#include "Stm32/Uart/Config.hpp"

class UartLessonApplication {
public:
    void init();
    void update();

private:
    std::uint8_t rxStorage_[
        UartLessonConfig::UartRxBufferSize] = {};
    std::uint8_t txStorage_[
        UartLessonConfig::UartTxBufferSize] = {};
    EncoderTimer encoderTimer_{
        UartLessonConfig::EncoderTimer};
    IncrementalEncoder encoder_{
        encoderTimer_,
        UartLessonConfig::EncoderCountsPerDetent};
    PwmTimer servoTimer_{
        UartLessonConfig::ServoTimer};
    Sg90 servo_{
        servoTimer_,
        UartLessonConfig::Servo};
    UartPort uart_{
        UartLessonConfig::Uart,
        rxStorage_,
        UartLessonConfig::UartRxBufferSize,
        txStorage_,
        UartLessonConfig::UartTxBufferSize};
    EncoderUartServoController controller_{
        encoder_,
        servo_,
        uart_,
        UartLessonConfig::Controller};
};
