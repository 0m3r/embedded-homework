#pragma once

#include <cstddef>
#include <cstdint>

#include "Core/Audio/Note.hpp"
#include "Hardware/ToneTimer.hpp"

namespace Config {
inline const ToneTimerConfig BuzzerTimer{
    TIM2,
    TIM_CHANNEL_2,
    GPIOA,
    GPIO_PIN_1,
    GPIO_AF1_TIM2,
    1'000'000};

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
constexpr std::uint32_t NoteGapMs = 50;
constexpr std::uint32_t MelodyRepeatDelayMs = 2'000;
}
