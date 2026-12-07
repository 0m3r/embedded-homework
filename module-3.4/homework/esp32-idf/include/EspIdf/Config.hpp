#pragma once

#include <cstddef>
#include <cstdint>

#include "Core/Audio/Note.hpp"
#include "EspIdf/Hardware/LedcTone.hpp"
#include "driver/gpio.h"

namespace Config {
constexpr std::uint32_t TickPeriodMs = 50;
constexpr std::uint32_t NoteGapMs = 50;
constexpr std::uint32_t MelodyRepeatDelayMs = 2'000;

inline const LedcToneConfig BuzzerTone{
    LEDC_TIMER_0,
    LEDC_CHANNEL_0,
    GPIO_NUM_15,
    LEDC_TIMER_10_BIT,
    1'000};

constexpr Note ImperialMarch[] = {
    {440, 500},
    {440, 500},
    {440, 500},
    {349, 350},
    {523, 150},
    {440, 500},
    {349, 350},
    {523, 150},
    {440, 900},
    {659, 500},
    {659, 500},
    {659, 500},
    {698, 350},
    {523, 150},
    {415, 500},
    {349, 350},
    {523, 150},
    {440, 900}};

constexpr std::size_t ImperialMarchNoteCount =
    sizeof(ImperialMarch) / sizeof(ImperialMarch[0]);
}
