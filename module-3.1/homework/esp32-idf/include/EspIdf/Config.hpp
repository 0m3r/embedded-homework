#pragma once

#include <cstdint>

#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

namespace Config {
constexpr adc_channel_t LdrChannel = ADC_CHANNEL_3;
constexpr gpio_num_t LdrPin = GPIO_NUM_4;
constexpr gpio_num_t LedPin = GPIO_NUM_15;

constexpr std::uint32_t ReferenceMillivolts = 3'300;
constexpr std::uint16_t AdcMaxCode = 4'095;
constexpr std::uint16_t DarkThreshold = 2'100;
constexpr std::uint16_t LightThreshold = 2'700;
constexpr std::uint32_t SamplePeriodMs = 50;
constexpr std::uint32_t ReportPeriodMs = 500;

static_assert(DarkThreshold < LightThreshold);
}
