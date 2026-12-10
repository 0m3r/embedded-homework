#pragma once

#include <cstdint>

#include "Core/Control/ServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "EspIdf/Hardware/LedcPwm.hpp"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

namespace Config {

constexpr std::uint32_t UpdatePeriodMs = 20;
constexpr adc_channel_t PotentiometerChannel = ADC_CHANNEL_3;
constexpr gpio_num_t PotentiometerPin = GPIO_NUM_4;
constexpr std::uint16_t AdcMaximum = 4'095;
constexpr std::uint32_t ReferenceMillivolts = 3'300;
constexpr std::uint32_t HeaderRepeatRows = 20;

inline const LedcPwmConfig ServoPwm{
    LEDC_TIMER_0,
    LEDC_CHANNEL_0,
    GPIO_NUM_16,
    50,
    LEDC_TIMER_14_BIT};

constexpr Sg90Config Servo{
    500,
    2'400,
    1};

constexpr ServoControllerConfig ServoController{
    0,
    AdcMaximum,
    270};

}
