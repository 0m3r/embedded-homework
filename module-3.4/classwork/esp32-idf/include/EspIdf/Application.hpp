#pragma once

#include "Core/Audio/Buzzer.hpp"
#include "Core/Audio/Melody.hpp"
#include "EspIdf/Config.hpp"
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

    LedcTone toneOutput_{Config::BuzzerTone};
    Buzzer buzzer_{toneOutput_};
    Melody melody_{
        buzzer_,
        Config::ImperialMarch,
        Config::ImperialMarchNoteCount,
        Config::NoteGapMs,
        Config::MelodyRepeatDelayMs};
    Logger logger_{"TONE"};
    esp_timer_handle_t tickTimer_ = nullptr;
};
