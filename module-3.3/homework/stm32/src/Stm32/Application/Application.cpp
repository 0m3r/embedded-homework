#include "Application/Application.hpp"

#include <cstdio>

#include "stm32f4xx_hal.h"

extern "C" void Error_Handler();

namespace {
Application application;
}

void Application::init()
{
    if (!logger_.init() ||
        !analogInput_.init() ||
        !led_.init() ||
        !motor_.init() ||
        !vrefTimer_.init(Config::VrefSampleFrequencyHz) ||
        !analogInput_.start() ||
        !vrefTimer_.start()) {
        Error_Handler();
    }

    logger_.log(
        "STM32 PWM: PA0 pot, PA1 LED, PA2 UART, PA3 motor\r\n");
    logger_.log(
        " RAW | AVG8 | LED % | MOTOR % | CALI mV\r\n");
    logger_.log(
        "-----+------+-------+---------+--------\r\n");
}

void Application::update()
{
    std::uint16_t raw = 0;
    if (analogInput_.read(raw) && analogInput_.vrefRaw() != 0) {
        const auto calibratedMillivolts = AdcMath::rawToMillivolts(
            raw,
            analogInput_.maxCode(),
            analogInput_.referenceMillivolts());
        const auto reading = potentiometer_.update(
            raw,
            static_cast<std::uint16_t>(calibratedMillivolts));

        led_.setBrightness(
            reading.averageRaw,
            Config::AdcMaxCode);
        motor_.setSpeed(
            reading.averageRaw,
            Config::AdcMaxCode);

        ++sampleCount_;
        if (sampleCount_ >= Config::PrintEverySamples) {
            sampleCount_ = 0;
            report(reading);
        }
    }

    logger_.update();
}

void Application::report(const PotentiometerReading& reading)
{
    if (row_ != 0 && row_ % 20U == 0) {
        logger_.log(
            " RAW | AVG8 | LED % | MOTOR % | CALI mV\r\n");
        logger_.log(
            "-----+------+-------+---------+--------\r\n");
    }

    const auto dutyHundredths = static_cast<std::uint32_t>(
        reading.averageRaw) * 10'000U / Config::AdcMaxCode;

    char message[104] = {};
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %4u | %3lu.%02lu | %3lu.%02lu | %7lu\r\n",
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

extern "C" void appInit()
{
    application.init();
}

extern "C" void appUpdate()
{
    application.update();
}
