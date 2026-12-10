#include "EspIdf/Hardware/LedcPwm.hpp"

#include <algorithm>

LedcPwm::LedcPwm(const LedcPwmConfig& config)
    : config_(config)
{
}

bool LedcPwm::init()
{
    ledc_timer_config_t timerConfig = {};
    timerConfig.speed_mode = LEDC_LOW_SPEED_MODE;
    timerConfig.duty_resolution = config_.resolution;
    timerConfig.timer_num = config_.timer;
    timerConfig.freq_hz = config_.frequencyHz;
    timerConfig.clk_cfg = LEDC_AUTO_CLK;
    if (ledc_timer_config(&timerConfig) != ESP_OK) {
        return false;
    }

    ledc_channel_config_t channelConfig = {};
    channelConfig.gpio_num = config_.pin;
    channelConfig.speed_mode = LEDC_LOW_SPEED_MODE;
    channelConfig.channel = config_.channel;
    channelConfig.timer_sel = config_.timer;
    channelConfig.duty = 0;
    channelConfig.hpoint = 0;
    return ledc_channel_config(&channelConfig) == ESP_OK;
}

void LedcPwm::setDuty(
    std::uint16_t value,
    std::uint16_t maxValue)
{
    if (maxValue == 0) {
        return;
    }

    value = std::min(value, maxValue);
    const auto maxDuty =
        (1UL << static_cast<std::uint32_t>(config_.resolution)) - 1UL;
    const auto duty =
        static_cast<std::uint32_t>(value) * maxDuty / maxValue;

    ledc_set_duty(LEDC_LOW_SPEED_MODE, config_.channel, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, config_.channel);
}
