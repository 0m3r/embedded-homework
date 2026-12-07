#pragma once

#include "Core/Audio/Buzzer.hpp"
#include "Core/Audio/Melody.hpp"
#include "Hardware/DebugLogger.hpp"
#include "Hardware/ToneTimer.hpp"
#include "Stm32/Config.hpp"

class Application {
public:
    void init();
    void update();

private:
    ToneTimer toneTimer_{Config::BuzzerTimer};
    Buzzer buzzer_{toneTimer_};
    Melody melody_{
        buzzer_,
        Config::ImperialMarch,
        Config::ImperialMarchNoteCount,
        Config::NoteGapMs,
        Config::MelodyRepeatDelayMs};
    DebugLogger logger_{};
};

extern "C" void appInit();
extern "C" void appUpdate();
