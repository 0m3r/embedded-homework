#pragma once

#include <cstddef>
#include <cstdint>

#include "Application/SafeController.hpp"
#include "Core/Audio/Note.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Hardware/ButtonInput.hpp"
#include "Hardware/EncoderTimer.hpp"
#include "Hardware/PwmTimer.hpp"
#include "Hardware/ToneTimer.hpp"

namespace Config {

inline const PwmTimerConfig ServoTimer{
    TIM2,
    TIM_CHANNEL_2,
    GPIOA,
    GPIO_PIN_1,
    GPIO_AF1_TIM2,
    50,
    1'000'000,
    true};

inline const EncoderTimerConfig EncoderTimer{
    TIM4,
    GPIOB,
    GPIO_PIN_6,
    GPIO_PIN_7,
    GPIO_AF2_TIM4,
    15};

inline const ButtonInputConfig EncoderButton{
    GPIOB,
    GPIO_PIN_8,
    GPIO_PULLUP,
    false};

inline const ToneTimerConfig BuzzerTimer{
    TIM3,
    TIM_CHANNEL_1,
    GPIOA,
    GPIO_PIN_6,
    GPIO_AF2_TIM3,
    1'000'000};

constexpr Sg90Config Servo{
    500,
    2'400,
    1};

constexpr std::uint16_t EncoderCountsPerDetent = 4;
constexpr std::uint32_t ButtonDebounceMs = 30;
constexpr std::int16_t ServoLockedDegrees = 10;
constexpr std::int16_t ServoUnlockedDegrees = 90;
constexpr std::uint32_t ToneGapMs = 40;

constexpr std::uint8_t Pin[] = {4, 2, 6, 8};
constexpr SafeControllerConfig Safe{
    Pin,
    sizeof(Pin) / sizeof(Pin[0]),
    3};

constexpr Note SuccessSignal[] = {
    {523, 100},
    {659, 100},
    {784, 220},
};
constexpr std::size_t SuccessSignalCount =
    sizeof(SuccessSignal) / sizeof(SuccessSignal[0]);

constexpr Note ErrorSignal[] = {
    {220, 150},
    {165, 250},
};
constexpr std::size_t ErrorSignalCount =
    sizeof(ErrorSignal) / sizeof(ErrorSignal[0]);

constexpr Note AlarmSignal[] = {
    {880, 180},
    {440, 180},
    {880, 180},
    {440, 180},
    {880, 180},
    {440, 180},
    {880, 180},
    {440, 300},
};
constexpr std::size_t AlarmSignalCount =
    sizeof(AlarmSignal) / sizeof(AlarmSignal[0]);

}
