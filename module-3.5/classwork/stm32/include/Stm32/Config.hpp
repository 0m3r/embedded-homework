#pragma once

#include "Core/Control/ServoController.hpp"
#include "Core/Hardware/ContinuousServo.hpp"
#include "Core/Hardware/PositionalServo.hpp"
#include "Core/Hardware/Sg90.hpp"

namespace Config {

#if defined(SERVO_CONTINUOUS)
using ActiveServo = ContinuousServo;
constexpr ContinuousServoConfig Servo{
    500,
    1'450,
    2'400,
    20,
    20'000};
#else
using ActiveServo = Sg90;
constexpr Sg90Config Servo{
    500,
    2'400,
    1};
#endif

constexpr ServoControllerConfig ServoController{
    0,
    4'095,
    20};

}
