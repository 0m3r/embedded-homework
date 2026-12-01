#include "EspIdf/Application.hpp"

#include <cstdio>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace {
void formatBinary12(std::uint16_t value, char (&text)[13])
{
    for (std::uint32_t bit = 0; bit < 12; ++bit) {
        const auto mask = 1U << (11U - bit);
        text[bit] = (value & mask) != 0U ? '1' : '0';
    }
    text[12] = '\0';
}

void printHeader(ILogger& logger)
{
    logger.log(" RAW | AVG16 |   mV | LIGHT | LED | 12-bit binary");
    logger.log("-----+-------+------+-------+-----+--------------");
}
}

esp_err_t Application::init()
{
    auto result = led_.init();
    if (result != ESP_OK) {
        return result;
    }

    result = analogInput_.init();
    if (result != ESP_OK) {
        return result;
    }

    char message[96] = {};
    std::snprintf(
        message,
        sizeof(message),
        "ADC1 GPIO%d, SMA16, thresholds %u/%u, LED GPIO%d",
        Config::LdrPin,
        Config::DarkThreshold,
        Config::LightThreshold,
        Config::LedPin);
    logger_.log(message);
    printHeader(logger_);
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
            logger_.log("ERROR: ADC read failed");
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

void Application::report(const LdrReading& reading)
{
    if (row_ != 0 && row_ % 20U == 0) {
        printHeader(logger_);
    }

    char binary[13] = {};
    char message[96] = {};
    formatBinary12(reading.analog.raw, binary);
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %5u | %4lu | %3lu %% | %3s | %s",
        reading.analog.raw,
        reading.analog.averageRaw,
        static_cast<unsigned long>(reading.analog.millivolts),
        static_cast<unsigned long>(reading.lightPercent),
        led_.isOn() ? "ON" : "OFF",
        binary);
    logger_.log(message);
    ++row_;
}
