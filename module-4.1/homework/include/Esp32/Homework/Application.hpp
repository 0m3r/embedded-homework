#pragma once

#include "Application/UartRemoteLedController.hpp"
#include "Core/Input/DebouncedButton.hpp"
#include "Esp32/Hardware/ArduinoUartPort.hpp"
#include "Esp32/Hardware/ButtonInput.hpp"
#include "Esp32/Hardware/DualLedOutput.hpp"
#include "Esp32/Hardware/Logger.hpp"
#include "Esp32/Homework/Config.hpp"

class Esp32HomeworkApplication {
public:
    bool init();
    void update();

private:
    ButtonInput buttonInput_{Esp32HomeworkConfig::Button};
    DebouncedButton button_{
        buttonInput_,
        Esp32HomeworkConfig::ButtonDebounceMs};
    DualLedOutput leds_{Esp32HomeworkConfig::Leds};
    ArduinoUartPort uart_{Esp32HomeworkConfig::Uart};
    Logger logger_{};
    UartRemoteLedController controller_{
        button_,
        leds_,
        uart_,
        logger_,
        Esp32HomeworkConfig::Controller};
    bool initialized_ = false;
};
