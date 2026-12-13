#pragma once

#include <cstddef>
#include <cstdint>

#include "Application/SafeController.hpp"
#include "Core/Audio/Note.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "EspIdf/Hardware/ButtonInput.hpp"
#include "EspIdf/Hardware/EncoderGpio.hpp"
#include "EspIdf/Hardware/LedcPwm.hpp"
#include "EspIdf/Hardware/LedcTone.hpp"

namespace Config {

constexpr gpio_num_t EncoderClockPin = GPIO_NUM_4;
constexpr gpio_num_t EncoderDataPin = GPIO_NUM_5;
constexpr gpio_num_t EncoderButtonPin = GPIO_NUM_6;

constexpr EncoderGpioConfig Encoder{
    EncoderClockPin,
    EncoderDataPin};

constexpr ButtonInputConfig EncoderButton{
    EncoderButtonPin,
    true};

constexpr LedcPwmConfig ServoPwm{
    LEDC_TIMER_0,
    LEDC_CHANNEL_0,
    GPIO_NUM_16,
    50,
    LEDC_TIMER_14_BIT};

constexpr LedcToneConfig Buzzer{
    LEDC_TIMER_1,
    LEDC_CHANNEL_1,
    GPIO_NUM_17,
    1'000,
    LEDC_TIMER_10_BIT};

constexpr Sg90Config Servo{
    500,
    2'400,
    1};

constexpr std::uint32_t UpdatePeriodUs = 1'000;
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
