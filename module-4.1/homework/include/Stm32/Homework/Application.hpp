#pragma once

#include <cstdint>

#include "Application/UartRemoteLedController.hpp"
#include "Core/Input/DebouncedButton.hpp"
#include "Core/Logging/NullLogger.hpp"
#include "Hardware/ButtonInput.hpp"
#include "Hardware/DualLedOutput.hpp"
#include "Hardware/UartPort.hpp"
#include "Stm32/Homework/Config.hpp"

class Stm32HomeworkApplication {
public:
    void init();
    void update();

private:
    std::uint8_t rxStorage_[
        Stm32HomeworkConfig::UartRxBufferSize] = {};
    std::uint8_t txStorage_[
        Stm32HomeworkConfig::UartTxBufferSize] = {};
    ButtonInput buttonInput_{Stm32HomeworkConfig::Button};
    DebouncedButton button_{
        buttonInput_,
        Stm32HomeworkConfig::ButtonDebounceMs};
    DualLedOutput leds_{Stm32HomeworkConfig::Leds};
    NullLogger logger_{};
    UartPort uart_{
        Stm32HomeworkConfig::Uart,
        rxStorage_,
        Stm32HomeworkConfig::UartRxBufferSize,
        txStorage_,
        Stm32HomeworkConfig::UartTxBufferSize};
    UartRemoteLedController controller_{
        button_,
        leds_,
        uart_,
        logger_,
        Stm32HomeworkConfig::Controller};
};
