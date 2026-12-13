#pragma once

#include <cstdint>

#include "Application/SafeController.hpp"
#include "Core/Audio/ToneSequence.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Input/DebouncedButton.hpp"
#include "Core/Sensor/IncrementalEncoder.hpp"
#include "Esp32/Config.hpp"
#include "Esp32/Hardware/ButtonInput.hpp"
#include "Esp32/Hardware/EncoderGpio.hpp"
#include "Esp32/Hardware/LedcPwm.hpp"
#include "Esp32/Hardware/LedcTone.hpp"
#include "Esp32/Hardware/Logger.hpp"

class Application {
public:
    bool init();
    void update();

private:
    void handleSafeEvent(
        SafeEvent event,
        std::uint32_t nowMs);
    void logAttempts(const char* message);
    void startPinEntry();

    EncoderGpio encoderCounter_{Config::Encoder};
    IncrementalEncoder encoder_{
        encoderCounter_,
        Config::EncoderCountsPerDetent};
    ButtonInput buttonInput_{Config::EncoderButton};
    DebouncedButton button_{
        buttonInput_,
        Config::ButtonDebounceMs};
    LedcPwm servoPwm_{Config::ServoPwm};
    Sg90 servo_{servoPwm_, Config::Servo};
    LedcTone buzzer_{Config::Buzzer};
    ToneSequence tones_{buzzer_, Config::ToneGapMs};
    SafeController safe_{Config::Safe};
    Logger logger_{};
    bool initialized_ = false;
};
