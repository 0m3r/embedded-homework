#pragma once

#include <cstddef>
#include <cstdint>

#include "Core/Audio/Note.hpp"
#include "EspIdf/Hardware/PwmWaveformTone.hpp"
#include "driver/gpio.h"

namespace Config {
constexpr std::uint32_t TickPeriodMs = 50;
constexpr std::uint32_t NoteGapMs = 50;
constexpr std::uint32_t MelodyRepeatDelayMs = 2'000;
constexpr std::uint32_t WaveformModeDurationMs = 11'500;

inline const PwmWaveformToneConfig BuzzerTone{
    LEDC_TIMER_0,
    LEDC_CHANNEL_0,
    GPIO_NUM_15,
    40'000,
    8'000};

constexpr Note CantinaBand[] = {
    {494, 180},
    {659, 180},
    {494, 180},
    {659, 180},
    {494, 180},
    {659, 180},
    {494, 360},
    {466, 180},
    {494, 180},
    {415, 180},
    {440, 180},
    {392, 180},
    {370, 180},
    {392, 360},

    {494, 180},
    {659, 180},
    {494, 180},
    {659, 180},
    {494, 180},
    {659, 180},
    {494, 360},
    {466, 180},
    {494, 180},
    {440, 180},
    {392, 180},
    {370, 180},
    {330, 180},
    {311, 180},
    {330, 420},

    {392, 180},
    {523, 180},
    {392, 180},
    {523, 180},
    {392, 180},
    {523, 180},
    {392, 360},
    {370, 180},
    {392, 180},
    {349, 180},
    {330, 180},
    {311, 180},
    {294, 180},
    {277, 180},
    {294, 420}};

constexpr std::size_t CantinaBandNoteCount =
    sizeof(CantinaBand) / sizeof(CantinaBand[0]);
}
