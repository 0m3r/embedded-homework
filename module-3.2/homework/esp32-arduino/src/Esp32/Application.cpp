#include "Esp32/Application.hpp"

#include <Arduino.h>
#include <cstdio>

namespace {
void printHeader(ILogger& logger)
{
    logger.log(" RAW | AVG8 | MANUAL mV | CALI mV | ERROR %");
    logger.log("-----+------+-----------+---------+--------");
}
}

void Application::init()
{
    Serial.begin(Config::SerialBaud);
    analogInput_.init();

    logger_.log(
        "ESP32-S3 Arduino ADC homework: GPIO4, 12 bit, attenuation 11 dB");
    logger_.log(
        "Nominal Vref: 1100 mV, manual full scale: 3300 mV");
    printHeader(logger_);
}

void Application::update()
{
    const auto now = millis();

    if (now - lastSampleMs_ < Config::SamplePeriodMs) {
        return;
    }
    lastSampleMs_ = now;

    std::uint16_t raw = 0;
    std::uint32_t calibratedMillivolts = 0;
    if (!analogInput_.readCalibrated(raw, calibratedMillivolts)) {
        return;
    }
    report(potentiometer_.update(
        raw,
        static_cast<std::uint16_t>(calibratedMillivolts)));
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
