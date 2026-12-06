#include "EspIdf/Application.hpp"

#include <cstdio>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace {
void printHeader(ILogger& logger)
{
    logger.log("-----+------+-------+---------+--------");
    logger.log(" RAW | AVG8 | LED % | MOTOR % | CALI mV");
    logger.log("-----+------+-------+---------+--------");
}
}

esp_err_t Application::init()
{
    const auto adcResult = analogInput_.init();
    if (adcResult != ESP_OK) {
        return adcResult;
    }
    if (!led_.init() || !motor_.init()) {
        return ESP_FAIL;
    }

    char message[96] = {};
    std::snprintf(
        message,
        sizeof(message),
        "ESP32-S3: pot GPIO%d, LED GPIO5, motor GPIO15",
        Config::PotentiometerPin);
    logger_.log(message);
    logger_.log("LED PWM 1 kHz, motor PWM 20 kHz");
    printHeader(logger_);
    return ESP_OK;
}

[[noreturn]] void Application::run()
{
    auto lastWake = xTaskGetTickCount();
    const auto samplePeriod = pdMS_TO_TICKS(Config::SamplePeriodMs);

    while (true) {
        std::uint16_t raw = 0;
        std::uint32_t calibratedMillivolts = 0;
        if (analogInput_.readCalibrated(raw, calibratedMillivolts)) {
            const auto reading = potentiometer_.update(
                raw,
                static_cast<std::uint16_t>(calibratedMillivolts));
            led_.setBrightness(reading.averageRaw, Config::AdcMaxCode);
            motor_.setSpeed(reading.averageRaw, Config::AdcMaxCode);
            report(reading);
        } else {
            logger_.log("ERROR: calibrated ADC read failed");
        }

        xTaskDelayUntil(&lastWake, samplePeriod);
    }
}

void Application::report(const PotentiometerReading& reading)
{
    if (row_ != 0 && row_ % 20U == 0) {
        printHeader(logger_);
    }

    const auto dutyHundredths = static_cast<std::uint32_t>(
        reading.averageRaw) * 10'000U / Config::AdcMaxCode;

    char message[96] = {};
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %4u | %3lu.%02lu | %3lu.%02lu | %7lu",
        reading.raw,
        reading.averageRaw,
        static_cast<unsigned long>(dutyHundredths / 100U),
        static_cast<unsigned long>(dutyHundredths % 100U),
        static_cast<unsigned long>(dutyHundredths / 100U),
        static_cast<unsigned long>(dutyHundredths % 100U),
        static_cast<unsigned long>(reading.calibratedMillivolts));
    logger_.log(message);
    ++row_;
}
