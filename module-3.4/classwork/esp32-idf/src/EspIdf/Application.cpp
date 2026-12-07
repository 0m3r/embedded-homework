#include "EspIdf/Application.hpp"

esp_err_t Application::init()
{
    if (!buzzer_.init()) {
        return ESP_FAIL;
    }

    modeStartedMs_ =
        static_cast<std::uint32_t>(esp_timer_get_time() / 1'000);
    if (!toneOutput_.setWaveform(Waveform::Square)) {
        return ESP_FAIL;
    }
    melody_.start(modeStartedMs_);

    const esp_timer_create_args_t timerArgs{
        &Application::onTick,
        this,
        ESP_TIMER_TASK,
        "melody_tick",
        true};
    auto result = esp_timer_create(&timerArgs, &tickTimer_);
    if (result != ESP_OK) {
        return result;
    }
    result = esp_timer_start_periodic(
        tickTimer_,
        Config::TickPeriodMs * 1'000U);
    if (result != ESP_OK) {
        return result;
    }

    logger_.log("ESP32-S3 waveform comparison: GPIO15");
    logger_.log("Mode 1/2: hardware square wave");
    return ESP_OK;
}

void Application::onTick(void* context)
{
    static_cast<Application*>(context)->update();
}

void Application::update()
{
    const auto now =
        static_cast<std::uint32_t>(esp_timer_get_time() / 1'000);

    if (now - modeStartedMs_ >= Config::WaveformModeDurationMs) {
        sineMode_ = !sineMode_;
        const auto waveform =
            sineMode_ ? Waveform::Sine : Waveform::Square;
        if (!toneOutput_.setWaveform(waveform)) {
            logger_.log("ERROR: waveform configuration failed");
            melody_.stop();
            return;
        }

        logger_.log(
            sineMode_
                ? "Mode 2/2: sine via 40 kHz PWM carrier"
                : "Mode 1/2: hardware square wave");
        modeStartedMs_ = now;
        melody_.start(now);
        return;
    }

    melody_.update(now);
}
