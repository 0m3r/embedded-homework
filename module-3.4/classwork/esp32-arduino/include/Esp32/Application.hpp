#pragma once

#include <cstdint>

#include "Core/Audio/Buzzer.hpp"
#include "Core/Audio/Melody.hpp"
#include "Esp32/Config.hpp"
#include "Esp32/Hardware/LedcTone.hpp"
#include "Esp32/Hardware/Logger.hpp"

class Application {
public:
    void init();
    void update();

private:
    LedcTone toneOutput_{Config::BuzzerTone};
    Buzzer buzzer_{toneOutput_};
    Melody melody_{
        buzzer_,
        Config::StarWarsMainTheme,
        Config::StarWarsMainThemeNoteCount,
        Config::NoteGapMs,
        Config::MelodyRepeatDelayMs};
    Logger logger_{};
    std::uint32_t lastTickMs_ = 0;
    bool initialized_ = false;
};
