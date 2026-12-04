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
        !pwmLed_.init(Config::PwmFrequencyHz) ||
        !analogInput_.start() ||
        !inputTimer_.start() ||
        !pwmLed_.start()) {
        Error_Handler();
    }

    logger_.log(
        "STM32 PWM: PA0 potentiometer -> PA1 LED, PA2 UART log\r\n");
    logger_.log(
        " RAW | AVG8 | DUTY % | CALI mV | VREF | VDDA\r\n");
    logger_.log(
        "-----+------+--------+---------+------+-----\r\n");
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
    pwmLed_.setDuty(reading.averageRaw, Config::AdcMaxCode);

    if (row_ != 0 && row_ % 20U == 0) {
        logger_.log(
            " RAW | AVG8 | DUTY % | CALI mV | VREF | VDDA\r\n");
        logger_.log(
            "-----+------+--------+---------+------+-----\r\n");
    }

    const auto dutyHundredths = static_cast<std::uint32_t>(
        reading.averageRaw) * 10'000U / Config::AdcMaxCode;

    char message[104] = {};
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %4u | %3lu.%02lu | %7lu | %4u | %4lu\r\n",
        reading.raw,
        reading.averageRaw,
        static_cast<unsigned long>(dutyHundredths / 100U),
        static_cast<unsigned long>(dutyHundredths % 100U),
        static_cast<unsigned long>(reading.calibratedMillivolts),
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
