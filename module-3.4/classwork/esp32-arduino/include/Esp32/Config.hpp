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

constexpr Note StarWarsMainTheme[] = {
    {466, 150},
    {466, 150},
    {466, 150},
    {698, 700},
    {1'047, 700},
    {932, 150},
    {880, 150},
    {784, 150},
    {1'397, 700},
    {1'047, 350},
    {932, 150},
    {880, 150},
    {784, 150},
    {1'397, 700},
    {1'047, 700}};

constexpr std::size_t StarWarsMainThemeNoteCount =
    sizeof(StarWarsMainTheme) / sizeof(StarWarsMainTheme[0]);
}
