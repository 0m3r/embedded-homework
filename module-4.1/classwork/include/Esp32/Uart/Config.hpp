#pragma once

#include <cstdint>

#include "Application/EncoderUartServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Esp32/Hardware/ArduinoUartPort.hpp"
#include "Esp32/Hardware/EncoderGpio.hpp"
#include "Esp32/Hardware/LedcPwm.hpp"

namespace Esp32UartLessonConfig {

constexpr EncoderGpioConfig Encoder{
    4,
    5};

constexpr LedcPwmConfig ServoPwm{
    16,
    0,
    50,
    14};

constexpr ArduinoUartPortConfig Uart{
    1,
    9,
    10,
    115'200};

constexpr Sg90Config Servo{
    500,
    2'400,
    1};

constexpr std::uint16_t EncoderCountsPerDetent = 4;
constexpr std::int16_t EncoderDegreesPerDetent = 5;

constexpr EncoderUartServoControllerConfig Controller{
    EncoderDegreesPerDetent,
    {3}};

}
