#pragma once

#include <cstdint>

#include "Core/Audio/IToneOutput.hpp"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_timer.h"

enum class Waveform {
    Square,
    Sine
};

struct PwmWaveformToneConfig {
    ledc_timer_t timer;
    ledc_channel_t channel;
    gpio_num_t pin;
    std::uint32_t sineCarrierHz;
    std::uint32_t sampleRateHz;
};

class PwmWaveformTone final : public IToneOutput {
public:
    explicit PwmWaveformTone(const PwmWaveformToneConfig& config);

    bool init() override;
    void setFrequency(std::uint32_t frequencyHz) override;
    void stop() override;

    bool setWaveform(Waveform waveform);

private:
    static void onSample(void* context);
    void generateSample();
    bool configureTimer(
        std::uint32_t frequencyHz,
        ledc_timer_bit_t resolution);
    void setDuty(std::uint32_t duty);

    const PwmWaveformToneConfig config_;
    esp_timer_handle_t sampleTimer_ = nullptr;
    volatile Waveform waveform_ = Waveform::Square;
    volatile std::uint32_t phase_ = 0;
    volatile std::uint32_t phaseStep_ = 0;
    volatile bool sampleEnabled_ = false;
};
