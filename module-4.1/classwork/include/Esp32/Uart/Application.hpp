#pragma once

#include "Application/EncoderUartServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Sensor/IncrementalEncoder.hpp"
#include "Esp32/Hardware/ArduinoUartPort.hpp"
#include "Esp32/Hardware/EncoderGpio.hpp"
#include "Esp32/Hardware/LedcPwm.hpp"
#include "Esp32/Uart/Config.hpp"

class Esp32UartLessonApplication {
public:
    bool init();
    void update();

private:
    EncoderGpio encoderCounter_{
        Esp32UartLessonConfig::Encoder};
    IncrementalEncoder encoder_{
        encoderCounter_,
        Esp32UartLessonConfig::EncoderCountsPerDetent};
    LedcPwm servoPwm_{
        Esp32UartLessonConfig::ServoPwm};
    Sg90 servo_{
        servoPwm_,
        Esp32UartLessonConfig::Servo};
    ArduinoUartPort uart_{
        Esp32UartLessonConfig::Uart};
    EncoderUartServoController controller_{
        encoder_,
        servo_,
        uart_,
        Esp32UartLessonConfig::Controller};
    bool initialized_ = false;
};
