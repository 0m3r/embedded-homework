#include "Application/Application.hpp"

#include <cstdio>

#include "stm32f4xx_hal.h"

extern "C" void Error_Handler();

namespace {
Application application;
}

void Application::init()
{
    if (!led_.init() ||
        !logger_.init() ||
        !analogInput_.init() ||
        !ldrTimer_.init(Config::SampleFrequencyHz) ||
        !vrefTimer_.init(Config::VrefSampleFrequencyHz) ||
        !analogInput_.start() ||
        !ldrTimer_.start() ||
        !vrefTimer_.start()) {
        Error_Handler();
    }

    logger_.log(
        "STM32 ADC calibration: TIM2 LDR 50 Hz, TIM5 VREFINT 10 Hz\r\n");
    logger_.log(
        " RAW | AVG16 | VREF | VDDA | NOM mV | CAL mV | DIFF | LED\r\n");
    logger_.log(
        "-----+-------+------+------+--------+--------+------+-----\r\n");
}

void Application::update()
{
    const auto now = HAL_GetTick();

    LdrReading reading = {};
    if (ldr_.update(reading)) {
        latest_ = reading;
        if (!hasReading_ || reading.stateChanged) {
            reading.dark ? led_.on() : led_.off();
        }
        hasReading_ = true;
    }

    if (hasReading_ && now - lastReportMs_ >= Config::ReportPeriodMs) {
        lastReportMs_ = now;
        report();
    }

    logger_.update();
}

void Application::report()
{
    if (row_ != 0 && row_ % 20U == 0) {
        logger_.log(
            " RAW | AVG16 | VREF | VDDA | NOM mV | CAL mV | DIFF | LED\r\n");
        logger_.log(
            "-----+-------+------+------+--------+--------+------+-----\r\n");
    }

    const auto nominalMillivolts =
        static_cast<std::uint32_t>(latest_.analog.averageRaw) *
        analogInput_.nominalReferenceMillivolts() /
        latest_.analog.maxCode;
    const auto difference =
        static_cast<std::int32_t>(latest_.analog.millivolts) -
        static_cast<std::int32_t>(nominalMillivolts);

    char message[112] = {};
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %5u | %4u | %4lu | %6lu | %6lu | %+4ld | %3s\r\n",
        latest_.analog.raw,
        latest_.analog.averageRaw,
        analogInput_.vrefRaw(),
        static_cast<unsigned long>(analogInput_.referenceMillivolts()),
        static_cast<unsigned long>(nominalMillivolts),
        static_cast<unsigned long>(latest_.analog.millivolts),
        static_cast<long>(difference),
        led_.isOn() ? "ON" : "OFF");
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
