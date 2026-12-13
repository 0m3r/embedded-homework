#pragma once

#include <cstdint>

#include "Application/SafeController.hpp"
#include "Core/Audio/ToneSequence.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Input/DebouncedButton.hpp"
#include "Core/Sensor/IncrementalEncoder.hpp"
#include "EspIdf/Config.hpp"
#include "EspIdf/Hardware/ButtonInput.hpp"
#include "EspIdf/Hardware/EncoderGpio.hpp"
#include "EspIdf/Hardware/LedcPwm.hpp"
#include "EspIdf/Hardware/LedcTone.hpp"
#include "EspIdf/Hardware/Logger.hpp"
#include "esp_err.h"
#include "esp_timer.h"

class Application {
public:
    esp_err_t init();

private:
    static void onTick(void* context);
    void update();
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
    esp_timer_handle_t updateTimer_ = nullptr;
};
