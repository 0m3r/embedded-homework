#pragma once

#include <cstddef>
#include <cstdint>

#include "Core/Audio/Note.hpp"
#include "Esp32/Hardware/LedcTone.hpp"

namespace Config {
constexpr std::uint32_t SerialBaud = 115'200;
constexpr std::uint32_t TickPeriodMs = 50;
constexpr std::uint32_t NoteGapMs = 50;
constexpr std::uint32_t MelodyRepeatDelayMs = 2'000;

inline const LedcToneConfig BuzzerTone{
    15,
    0,
    10,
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
