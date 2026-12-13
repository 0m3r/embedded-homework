#pragma once

#include <cstddef>
#include <cstdint>

#include "Application/SafeController.hpp"
#include "Core/Audio/Note.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Esp32/Hardware/ButtonInput.hpp"
#include "Esp32/Hardware/EncoderGpio.hpp"
#include "Esp32/Hardware/LedcPwm.hpp"
#include "Esp32/Hardware/LedcTone.hpp"

namespace Config {

constexpr std::uint32_t SerialBaud = 115'200;
constexpr std::uint8_t EncoderClockPin = 4;
constexpr std::uint8_t EncoderDataPin = 5;
constexpr std::uint8_t EncoderButtonPin = 6;

constexpr EncoderGpioConfig Encoder{
    EncoderClockPin,
    EncoderDataPin};

constexpr ButtonInputConfig EncoderButton{
    EncoderButtonPin,
    true};

constexpr LedcPwmConfig ServoPwm{
    16,
    0,
    50,
    14};

constexpr LedcToneConfig Buzzer{
    17,
    1,
    10,
    1'000};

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
