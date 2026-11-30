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

    AnalogReading reading = {};
    if (reader_.read(reading)) {
        latest_ = reading;
        hasReading_ = true;
        updateLightState();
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

void Application::updateLightState()
{
    if (!dark_ && latest_.averageRaw < Config::DarkThreshold) {
        dark_ = true;
        led_.on();
    } else if (dark_ && latest_.averageRaw > Config::LightThreshold) {
        dark_ = false;
        led_.off();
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
    formatBinary12(latest_.raw, binary);
    const auto lightPercent =
        static_cast<std::uint32_t>(latest_.averageRaw) * 100U / 4'095U;
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %5u | %4lu | %3lu %% | %3s | %s\r\n",
        latest_.raw,
        latest_.averageRaw,
        static_cast<unsigned long>(latest_.millivolts),
        static_cast<unsigned long>(lightPercent),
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
