#pragma once

#include "Core/Audio/Buzzer.hpp"
#include "Core/Audio/Melody.hpp"
#include "EspIdf/Config.hpp"
#include "EspIdf/Hardware/PwmWaveformTone.hpp"
#include "EspIdf/Hardware/Logger.hpp"
#include "esp_err.h"
#include "esp_timer.h"

class Application {
public:
    esp_err_t init();

private:
    static void onTick(void* context);
    void update();

    PwmWaveformTone toneOutput_{Config::BuzzerTone};
    Buzzer buzzer_{toneOutput_};
    Melody melody_{
        buzzer_,
        Config::CantinaBand,
        Config::CantinaBandNoteCount,
        Config::NoteGapMs,
        Config::MelodyRepeatDelayMs};
    Logger logger_{"TONE"};
    esp_timer_handle_t tickTimer_ = nullptr;
    std::uint32_t modeStartedMs_ = 0;
    bool sineMode_ = false;
};
