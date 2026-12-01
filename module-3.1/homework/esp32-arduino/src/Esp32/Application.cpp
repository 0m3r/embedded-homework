#include "Esp32/Application.hpp"

#include <Arduino.h>
#include <cstdio>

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

void Application::init()
{
    Serial.begin(Config::SerialBaud);
    analogInput_.init();
    led_.init();

    logger_.log("ESP32-S3 LDR ready: GPIO4 ADC1, SMA16, LED GPIO15");
    printHeader(logger_);
}

void Application::update()
{
    const auto now = millis();

    if (now - lastSampleMs_ < Config::SamplePeriodMs) {
        return;
    }
    lastSampleMs_ = now;

    LdrReading reading = {};
    if (!ldr_.update(reading)) {
        return;
    }

    apply(reading);

    if (now - lastReportMs_ >= Config::ReportPeriodMs) {
        lastReportMs_ = now;
        report(reading);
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
