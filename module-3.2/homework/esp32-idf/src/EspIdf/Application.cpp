#include "EspIdf/Application.hpp"

#include <cstdio>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace {
void printHeader(ILogger& logger)
{
    logger.log(" RAW | AVG8 | MANUAL mV | CALI mV | ERROR %");
    logger.log("-----+------+-----------+---------+--------");
}
}

esp_err_t Application::init()
{
    const auto result = analogInput_.init();
    if (result != ESP_OK) {
        return result;
    }

    char message[96] = {};
    std::snprintf(
        message,
        sizeof(message),
        "ESP32-S3 ESP-IDF: GPIO%d, 12 bit, attenuation %lu dB",
        Config::PotentiometerPin,
        static_cast<unsigned long>(Config::AttenuationDecibels));
    logger_.log(message);
    logger_.log(
        "Curve fitting calibration, nominal Vref 1100 mV");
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
            report(potentiometer_.update(
                raw,
                static_cast<std::uint16_t>(calibratedMillivolts)));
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

    char message[80] = {};
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %4u | %9lu | %7lu | %4lu.%02lu",
        reading.raw,
        reading.averageRaw,
        static_cast<unsigned long>(reading.manualMillivolts),
        static_cast<unsigned long>(reading.calibratedMillivolts),
        static_cast<unsigned long>(reading.errorHundredthsPercent / 100U),
        static_cast<unsigned long>(reading.errorHundredthsPercent % 100U));
    logger_.log(message);
    ++row_;
}
