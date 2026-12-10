#include "Application/Application.hpp"

#include <cstdio>

extern "C" void Error_Handler();

namespace {
Application application;
}

void Application::init()
{
    if (!logger_.init() ||
        !analogInput_.init() ||
        !servo_.init() ||
        !controller_.init() ||
        !analogInput_.start()) {
        Error_Handler();
    }

    logger_.log(
        "SG90 control: PA0 ADC, PA1 TIM2_CH2, PA2 UART\r\n");
    logger_.log(
        "1:1 angle, shared range 0..180 deg, pot travel 270 deg\r\n");
    logHeader();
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
        " RAW | AVG8 | POT deg | SERVO deg | PULSE us\r\n");
    logger_.log(
        "-----+------+---------+-----------+---------\r\n");
}

void Application::logStatus()
{
    if (loggedRows_ != 0 &&
        loggedRows_ % Config::HeaderRepeatRows == 0) {
        logHeader();
    }

    const auto& status = controller_.status();
    char message[96] = {};
    std::snprintf(
        message,
        sizeof(message),
        "%4u | %4u | %7u | %9d | %7u\r\n",
        status.raw,
        status.averageRaw,
        status.potentiometerAngleDegrees,
        status.command,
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
