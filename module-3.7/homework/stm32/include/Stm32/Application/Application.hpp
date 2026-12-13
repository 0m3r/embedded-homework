#pragma once

#include <cstdint>

#include "Application/SafeController.hpp"
#include "Core/Audio/ToneSequence.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Input/DebouncedButton.hpp"
#include "Core/Sensor/IncrementalEncoder.hpp"
#include "Hardware/ButtonInput.hpp"
#include "Hardware/DebugLogger.hpp"
#include "Hardware/EncoderTimer.hpp"
#include "Hardware/PwmTimer.hpp"
#include "Hardware/ToneTimer.hpp"
#include "Stm32/Config.hpp"

class Application {
public:
    void init();
    void update();

private:
    void handleSafeEvent(
        SafeEvent event,
        std::uint32_t nowMs);
    void logAttempts(const char* message);
    void startPinEntry();

    EncoderTimer encoderTimer_{Config::EncoderTimer};
    IncrementalEncoder encoder_{
        encoderTimer_,
        Config::EncoderCountsPerDetent};
    ButtonInput buttonInput_{Config::EncoderButton};
    DebouncedButton button_{
        buttonInput_,
        Config::ButtonDebounceMs};
    PwmTimer servoTimer_{Config::ServoTimer};
    Sg90 servo_{servoTimer_, Config::Servo};
    ToneTimer buzzerTimer_{Config::BuzzerTimer};
    ToneSequence tones_{
        buzzerTimer_,
        Config::ToneGapMs};
    SafeController safe_{Config::Safe};
    DebugLogger logger_{};
};

extern "C" void appInit();
extern "C" void appUpdate();
