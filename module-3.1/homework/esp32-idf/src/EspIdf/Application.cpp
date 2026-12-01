#include "EspIdf/Application.hpp"

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace {
constexpr const char* Tag = "LDR";
}

esp_err_t Application::init()
{
    auto result = led_.init();
    if (result != ESP_OK) {
        return result;
    }

    result = adc_.init();
    if (result != ESP_OK) {
        return result;
    }

    ESP_LOGI(
        Tag,
        "ADC1 GPIO%d, SMA16, thresholds %u/%u, LED GPIO%d",
        Config::LdrPin,
        Config::DarkThreshold,
        Config::LightThreshold,
        Config::LedPin);
    return ESP_OK;
}

[[noreturn]] void Application::run()
{
    auto lastWake = xTaskGetTickCount();
    const auto samplePeriod = pdMS_TO_TICKS(Config::SamplePeriodMs);

    while (true) {
        LdrReading reading = {};
        if (ldr_.update(reading)) {
            apply(reading);

            elapsedSinceReportMs_ += Config::SamplePeriodMs;
            if (elapsedSinceReportMs_ >= Config::ReportPeriodMs) {
                elapsedSinceReportMs_ = 0;
                report(reading);
            }
        } else {
            ESP_LOGE(Tag, "ADC read failed");
        }

        xTaskDelayUntil(&lastWake, samplePeriod);
    }
}

void Application::apply(const LdrReading& reading)
{
    if (!hasReading_ || reading.stateChanged) {
        led_.set(reading.dark);
    }
    hasReading_ = true;
}

void Application::report(const LdrReading& reading) const
{
    ESP_LOGI(
        Tag,
        "RAW=%4u SMA=%4u MV=%4lu LIGHT=%3lu%% STATE=%s LED=%s",
        reading.analog.raw,
        reading.analog.averageRaw,
        static_cast<unsigned long>(reading.analog.millivolts),
        static_cast<unsigned long>(reading.lightPercent),
        reading.dark ? "DARK" : "LIGHT",
        led_.isOn() ? "ON" : "OFF");
}
