#include "EspIdf/Hardware/PwmWaveformTone.hpp"

#include <cstddef>

#include "esp_err.h"

namespace {
constexpr std::uint8_t SineLut[] = {
    128, 140, 152, 165, 176, 188, 198, 208,
    218, 226, 234, 240, 245, 250, 253, 254,
    255, 254, 253, 250, 245, 240, 234, 226,
    218, 208, 198, 188, 176, 165, 152, 140,
    128, 115, 103, 90, 79, 67, 57, 47,
    37, 29, 21, 15, 10, 5, 2, 1,
    0, 1, 2, 5, 10, 15, 21, 29,
    37, 47, 57, 67, 79, 90, 103, 115};

constexpr std::uint32_t SineLutIndexShift = 26;
}

PwmWaveformTone::PwmWaveformTone(
    const PwmWaveformToneConfig& config)
    : config_(config)
{
}

bool PwmWaveformTone::init()
{
    if (!configureTimer(1'000, LEDC_TIMER_10_BIT)) {
        return false;
    }

    ledc_channel_config_t channelConfig = {};
    channelConfig.gpio_num = config_.pin;
    channelConfig.speed_mode = LEDC_LOW_SPEED_MODE;
    channelConfig.channel = config_.channel;
    channelConfig.timer_sel = config_.timer;
    channelConfig.duty = 0;
    channelConfig.hpoint = 0;
    if (ledc_channel_config(&channelConfig) != ESP_OK) {
        return false;
    }

    const esp_timer_create_args_t timerArgs{
        &PwmWaveformTone::onSample,
        this,
        ESP_TIMER_TASK,
        "wave_sample",
        true};
    if (esp_timer_create(&timerArgs, &sampleTimer_) != ESP_OK) {
        return false;
    }

    return esp_timer_start_periodic(
               sampleTimer_,
               1'000'000U / config_.sampleRateHz) == ESP_OK;
}

void PwmWaveformTone::setFrequency(std::uint32_t frequencyHz)
{
    if (frequencyHz == 0) {
        stop();
        return;
    }

    if (waveform_ == Waveform::Square) {
        sampleEnabled_ = false;
        if (ledc_set_freq(
                LEDC_LOW_SPEED_MODE,
                config_.timer,
                frequencyHz) != ESP_OK) {
            stop();
            return;
        }
        setDuty(1U << 9U);
        return;
    }

    phase_ = 0;
    phaseStep_ = static_cast<std::uint32_t>(
        (static_cast<std::uint64_t>(frequencyHz) << 32U) /
        config_.sampleRateHz);
    sampleEnabled_ = true;
}

void PwmWaveformTone::stop()
{
    sampleEnabled_ = false;
    setDuty(0);
}

bool PwmWaveformTone::setWaveform(Waveform waveform)
{
    stop();
    waveform_ = waveform;

    if (waveform == Waveform::Square) {
        return configureTimer(1'000, LEDC_TIMER_10_BIT);
    }

    return configureTimer(
        config_.sineCarrierHz,
        LEDC_TIMER_8_BIT);
}

void PwmWaveformTone::onSample(void* context)
{
    static_cast<PwmWaveformTone*>(context)->generateSample();
}

void PwmWaveformTone::generateSample()
{
    if (!sampleEnabled_ || waveform_ != Waveform::Sine) {
        return;
    }

    phase_ += phaseStep_;
    const auto index = static_cast<std::size_t>(
        phase_ >> SineLutIndexShift);
    setDuty(SineLut[index]);
}

bool PwmWaveformTone::configureTimer(
    std::uint32_t frequencyHz,
    ledc_timer_bit_t resolution)
{
    ledc_timer_config_t timerConfig = {};
    timerConfig.speed_mode = LEDC_LOW_SPEED_MODE;
    timerConfig.duty_resolution = resolution;
    timerConfig.timer_num = config_.timer;
    timerConfig.freq_hz = frequencyHz;
    timerConfig.clk_cfg = LEDC_AUTO_CLK;
    return ledc_timer_config(&timerConfig) == ESP_OK;
}

void PwmWaveformTone::setDuty(std::uint32_t duty)
{
    ledc_set_duty(LEDC_LOW_SPEED_MODE, config_.channel, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, config_.channel);
}
