#include "EspIdf/Hardware/LedcPwm.hpp"

#include <algorithm>

LedcPwm::LedcPwm(const LedcPwmConfig& config)
    : config_(config)
{
}

bool LedcPwm::init()
{
    ledc_timer_config_t timer = {};
    timer.speed_mode = LEDC_LOW_SPEED_MODE;
    timer.duty_resolution = config_.resolution;
    timer.timer_num = config_.timer;
    timer.freq_hz = config_.frequencyHz;
    timer.clk_cfg = LEDC_AUTO_CLK;
    if (ledc_timer_config(&timer) != ESP_OK) {
        return false;
    }

    ledc_channel_config_t channel = {};
    channel.gpio_num = config_.pin;
    channel.speed_mode = LEDC_LOW_SPEED_MODE;
    channel.channel = config_.channel;
    channel.timer_sel = config_.timer;
    channel.duty = 0;
    channel.hpoint = 0;
    return ledc_channel_config(&channel) == ESP_OK;
}

void LedcPwm::setDuty(
    std::uint16_t value,
    std::uint16_t maxValue)
{
    if (maxValue == 0) {
        return;
    }

    value = std::min(value, maxValue);
    const auto maximumDuty =
        (1UL << static_cast<std::uint32_t>(config_.resolution)) - 1UL;
    const auto duty =
        static_cast<std::uint32_t>(value) * maximumDuty / maxValue;
    ledc_set_duty(LEDC_LOW_SPEED_MODE, config_.channel, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, config_.channel);
}
