#include "Application/Application.hpp"

#include <cstdio>

extern "C" void Error_Handler();

namespace {
Application application;
}

void Application::init()
{
    if (!logger_.init() ||
        !servo_.init() ||
        !controller_.init()) {
        Error_Handler();
    }

    logger_.log(
        "Encoder servo: PB6 TIM4_CH1, PB7 TIM4_CH2\r\n");
    logger_.log(
        "SG90: PA1 TIM2_CH2, UART: PA2, X4: 4 counts/detent\r\n");
    logHeader();
    logStatus();
}

void Application::update()
{
    if (controller_.update()) {
        logStatus();
    }
    logger_.update();
}

void Application::logHeader()
{
    logger_.log(
        " COUNT | DELTA | DETENT | DIR | ANGLE | PULSE us\r\n");
    logger_.log(
        "-------+-------+--------+-----+-------+---------\r\n");
}

void Application::logStatus()
{
    if (loggedRows_ != 0 &&
        loggedRows_ % Config::HeaderRepeatRows == 0) {
        logHeader();
    }

    const auto& status = controller_.status();
    const auto direction =
        status.delta > 0 ? "CW" :
        status.delta < 0 ? "CCW" : "-";
    char message[96] = {};
    std::snprintf(
        message,
        sizeof(message),
        "%6ld | %5ld | %6ld | %3s | %5d | %7u\r\n",
        static_cast<long>(status.positionCounts),
        static_cast<long>(status.delta),
        static_cast<long>(status.positionDetents),
        direction,
        status.angleDegrees,
        status.pulseUs);
    logger_.log(message);
    ++loggedRows_;
}

extern "C" void appInit()
{
    application.init();
}

extern "C" void appUpdate()
{
    application.update();
}
