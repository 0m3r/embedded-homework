#pragma once

#include "Application/UartRemoteLedController.hpp"
#include "Esp32/Hardware/ArduinoUartPort.hpp"
#include "Esp32/Hardware/ButtonInput.hpp"
#include "Esp32/Hardware/DualLedOutput.hpp"

namespace Esp32HomeworkConfig {

constexpr ButtonInputConfig Button{
    4,
    true};

constexpr DualLedOutputConfig Leds{
    5,
    48,
    32};

constexpr ArduinoUartPortConfig Uart{
    1,
    9,
    10,
    115'200};

constexpr std::uint32_t ButtonDebounceMs = 30;
constexpr UartRemoteLedControllerConfig Controller{'T'};

}
