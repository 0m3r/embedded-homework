#include "EspIdf/Hardware/LedcTone.hpp"

LedcTone::LedcTone(const LedcToneConfig& config)
    : config_(config)
{
}

bool LedcTone::init()
{
    ledc_timer_config_t timer = {};
    timer.speed_mode = LEDC_LOW_SPEED_MODE;
    timer.duty_resolution = config_.resolution;
    timer.timer_num = config_.timer;
    timer.freq_hz = config_.initialFrequencyHz;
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
