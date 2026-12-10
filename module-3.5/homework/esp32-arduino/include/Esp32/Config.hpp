#pragma once

#include <cstdint>

#include "Core/Control/ServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Esp32/Hardware/LedcPwm.hpp"

namespace Config {

constexpr std::uint32_t SerialBaud = 115'200;
constexpr std::uint32_t UpdatePeriodMs = 20;
constexpr std::uint8_t PotentiometerPin = 4;
constexpr std::uint16_t AdcMaximum = 4'095;
constexpr std::uint32_t ReferenceMillivolts = 3'300;
constexpr std::uint32_t HeaderRepeatRows = 20;

constexpr LedcPwmConfig ServoPwm{
    16,
    0,
    50,
    14};

constexpr Sg90Config Servo{
    500,
    2'400,
    1};

constexpr ServoControllerConfig ServoController{
    0,
    AdcMaximum,
    270};

}
