#pragma once

#include <cstdint>

#include "EspIdf/Hardware/LedcPwm.hpp"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

namespace Config {
constexpr adc_channel_t PotentiometerChannel = ADC_CHANNEL_3;
constexpr gpio_num_t PotentiometerPin = GPIO_NUM_4;
constexpr std::uint32_t ManualFullScaleMillivolts = 3'300;
constexpr std::uint32_t NominalVrefMillivolts = 1'100;
constexpr std::uint32_t AttenuationDecibels = 12;
constexpr std::uint16_t AdcMaxCode = 4'095;
constexpr std::uint32_t SamplePeriodMs = 100;

inline const LedcPwmConfig LedPwm{
    LEDC_TIMER_0,
    LEDC_CHANNEL_0,
    GPIO_NUM_5,
    1'000,
    LEDC_TIMER_10_BIT};

inline const LedcPwmConfig MotorPwm{
    LEDC_TIMER_1,
    LEDC_CHANNEL_1,
    GPIO_NUM_15,
    20'000,
    LEDC_TIMER_10_BIT};
}
