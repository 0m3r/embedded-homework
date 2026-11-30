#include "Application/Application.hpp"

#include <cstdio>

#include "stm32f4xx_hal.h"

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
    logger_.log("STM32 LDR ready: PA0, 12 bit, 100 samples/s\r\n");
    logger_.log(" RAW | AVG16 |   mV | LIGHT | 12-bit binary\r\n");
    logger_.log("-----+-------+------+-------+--------------\r\n");
}

void Application::update()
{
    const auto now = HAL_GetTick();

    if (now - lastSampleMs_ >= Config::SamplePeriodMs) {
        lastSampleMs_ = now;
        hasReading_ = reader_.read(latest_);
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
        logger_.log(" RAW | AVG16 |   mV | LIGHT | 12-bit binary\r\n");
        logger_.log("-----+-------+------+-------+--------------\r\n");
    }

    char message[96] = {};
    char binary[13] = {};
    formatBinary12(latest_.raw, binary);
    const auto lightPercent =
        static_cast<std::uint32_t>(latest_.averageRaw) * 100U / 4'095U;
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %5u | %4lu | %3lu %% | %s\r\n",
        latest_.raw,
        latest_.averageRaw,
        static_cast<unsigned long>(latest_.millivolts),
        static_cast<unsigned long>(lightPercent),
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
