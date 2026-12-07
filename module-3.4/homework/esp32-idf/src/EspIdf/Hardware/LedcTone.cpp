#include "EspIdf/Hardware/LedcTone.hpp"

#include "esp_err.h"

LedcTone::LedcTone(const LedcToneConfig& config)
    : config_(config)
{
}

bool LedcTone::init()
{
    ledc_timer_config_t timerConfig = {};
    timerConfig.speed_mode = LEDC_LOW_SPEED_MODE;
    timerConfig.duty_resolution = config_.resolution;
    timerConfig.timer_num = config_.timer;
    timerConfig.freq_hz = config_.initialFrequencyHz;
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

void LedcTone::setFrequency(std::uint32_t frequencyHz)
{
    if (frequencyHz == 0) {
        stop();
        return;
    }

    if (ledc_set_freq(
            LEDC_LOW_SPEED_MODE,
            config_.timer,
            frequencyHz) != ESP_OK) {
        stop();
        return;
    }

    const auto duty =
        1UL << (static_cast<std::uint32_t>(config_.resolution) - 1U);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, config_.channel, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, config_.channel);
}

void LedcTone::stop()
{
    ledc_set_duty(LEDC_LOW_SPEED_MODE, config_.channel, 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, config_.channel);
}
