#include "Application/Application.hpp"

#include <cstdio>

#include "stm32f4xx_hal.h"

extern "C" void Error_Handler();

namespace {
Application application;

void formatBinary12(std::uint16_t value, char (&text)[13])
{
    for (std::uint32_t bit = 0; bit < 12; ++bit) {
        const auto mask = 1U << (11U - bit);
        text[bit] = (value & mask) != 0U ? '1' : '0';
    }
    text[12] = '\0';
}
}

void Application::init()
{
    led_.off();
    if (!analogInput_.start() || !Board::startSampling()) {
        Error_Handler();
    }

    logger_.log("STM32 LDR ready: TIM2 -> ADC1, 50 samples/s\r\n");
    logger_.log(" RAW | AVG16 |   mV | LIGHT | LED | 12-bit binary\r\n");
    logger_.log("-----+-------+------+-------+-----+--------------\r\n");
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

void Application::onAdcConversionComplete(ADC_HandleTypeDef* adc)
{
    if (adc == &Board::adc()) {
        analogInput_.onConversionComplete();
    }
}

void Application::report()
{
    if (row_ != 0 && row_ % 20U == 0) {
        logger_.log(
            " RAW | AVG16 |   mV | LIGHT | LED | 12-bit binary\r\n");
        logger_.log(
            "-----+-------+------+-------+-----+--------------\r\n");
    }

    char message[96] = {};
    char binary[13] = {};
    formatBinary12(latest_.analog.raw, binary);
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %5u | %4lu | %3lu %% | %3s | %s\r\n",
        latest_.analog.raw,
        latest_.analog.averageRaw,
        static_cast<unsigned long>(latest_.analog.millivolts),
        static_cast<unsigned long>(latest_.lightPercent),
        led_.isOn() ? "ON" : "OFF",
        binary);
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

extern "C" void appAdcConversionComplete(ADC_HandleTypeDef* adc)
{
    application.onAdcConversionComplete(adc);
}

extern "C" void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* adc)
{
    appAdcConversionComplete(adc);
}
