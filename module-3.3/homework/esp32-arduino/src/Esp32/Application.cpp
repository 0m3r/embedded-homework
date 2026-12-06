#include "Esp32/Application.hpp"

#include <Arduino.h>
#include <cstdio>

namespace {
void printHeader(ILogger& logger)
{
    logger.log("-----+------+-------+---------+--------");
    logger.log(" RAW | AVG8 | LED % | MOTOR % | CALI mV");
    logger.log("-----+------+-------+---------+--------");
}
}

void Application::init()
{
    Serial.begin(Config::SerialBaud);
    analogInput_.init();
    if (!led_.init() || !motor_.init()) {
        logger_.log("ERROR: PWM initialization failed");
        while (true) {
            delay(1'000);
        }
    }

    logger_.log("ESP32-S3 Arduino: pot GPIO4, LED GPIO5, motor GPIO15");
    logger_.log("LED PWM 1 kHz, motor PWM 20 kHz");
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
    const auto reading = potentiometer_.update(
        raw,
        static_cast<std::uint16_t>(calibratedMillivolts));
    led_.setBrightness(reading.averageRaw, Config::AdcMaxCode);
    motor_.setSpeed(reading.averageRaw, Config::AdcMaxCode);
    report(reading);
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
