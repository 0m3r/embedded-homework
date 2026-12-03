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
        !inputTimer_.init(Config::SampleFrequencyHz) ||
        !vrefTimer_.init(Config::VrefSampleFrequencyHz) ||
        !analogInput_.start() ||
        !inputTimer_.start() ||
        !vrefTimer_.start()) {
        Error_Handler();
    }

    logger_.log(
        "STM32 ADC homework: PA0 potentiometer, 12 bit, 10 samples/s\r\n");
    logger_.log(
        " RAW | AVG8 | MANUAL mV | CALI mV | ERROR % | VREF | VDDA\r\n");
    logger_.log(
        "-----+------+-----------+---------+---------+------+-----\r\n");
}

void Application::update()
{
    std::uint16_t raw = 0;
    if (analogInput_.read(raw) && analogInput_.vrefRaw() != 0) {
        const auto calibratedMillivolts = AdcMath::rawToMillivolts(
            raw,
            analogInput_.maxCode(),
            analogInput_.referenceMillivolts());
        report(potentiometer_.update(
            raw,
            static_cast<std::uint16_t>(calibratedMillivolts)));
    }

    logger_.update();
}

void Application::report(const PotentiometerReading& reading)
{
    if (row_ != 0 && row_ % 20U == 0) {
        logger_.log(
            " RAW | AVG8 | MANUAL mV | CALI mV | ERROR % | VREF | VDDA\r\n");
        logger_.log(
            "-----+------+-----------+---------+---------+------+-----\r\n");
    }

    char message[104] = {};
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %4u | %9lu | %7lu | %5lu.%02lu | %4u | %4lu\r\n",
        reading.raw,
        reading.averageRaw,
        static_cast<unsigned long>(reading.manualMillivolts),
        static_cast<unsigned long>(reading.calibratedMillivolts),
        static_cast<unsigned long>(reading.errorHundredthsPercent / 100U),
        static_cast<unsigned long>(reading.errorHundredthsPercent % 100U),
        analogInput_.vrefRaw(),
        static_cast<unsigned long>(analogInput_.referenceMillivolts()));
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
