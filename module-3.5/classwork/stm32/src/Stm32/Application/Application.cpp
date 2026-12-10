#include "Application/Application.hpp"

#include <cstdio>

#include "stm32f4xx_hal.h"

extern "C" void Error_Handler();

namespace {
Application application;
}

void Application::init()
{
    if (!analogInput_.init() ||
        !servo_.init() ||
        !logger_.init() ||
        !controller_.init(HAL_GetTick())) {
        Error_Handler();
    }

    logger_.log(
        "STM32 servo: PA0 ADC, PA1 TIM2_CH2, PA2 UART\r\n");
    logHeader();
    logStatus();
}

void Application::update()
{
    if (!controller_.update(HAL_GetTick())) {
        return;
    }
    logStatus();
}

void Application::logHeader()
{
    logger_.log(
        " RAW | AVG8 | MODE | COMMAND | PULSE us\r\n");
    logger_.log(
        "-----+------+------+---------+---------\r\n");
}

void Application::logStatus()
{
    if (row_ != 0 && row_ % 20U == 0) {
        logHeader();
    }

    const auto& status = controller_.status();
    const auto* mode =
        status.mode == ServoMode::Positional ? "POS" : "CONT";
    char message[128] = {};
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %4u | %4s | %7d | %7u\r\n",
        status.raw,
        status.averageRaw,
        mode,
        status.command,
        status.pulseUs);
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
