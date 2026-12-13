#include "Application/Application.hpp"

#include <cstdio>

#include "stm32f4xx_hal.h"

extern "C" void Error_Handler();

namespace {
Application application;
}

void Application::init()
{
    const auto nowMs = HAL_GetTick();
    if (!logger_.init() ||
        !encoder_.init() ||
        !button_.init(nowMs) ||
        !servo_.init() ||
        !tones_.init() ||
        !safe_.init()) {
        Error_Handler();
    }

    servo_.setCommand(Config::ServoLockedDegrees);
    logger_.log("\r\nModule 3.7 safe: PIN has 4 digits\r\n");
    logger_.log(
        "Rotate: increment; reverse: confirm; press: reset attempt\r\n");
    startPinEntry();
}

void Application::update()
{
    const auto nowMs = HAL_GetTick();
    auto detents = encoder_.update();
    while (detents != 0) {
        const std::int8_t direction = detents > 0 ? 1 : -1;
        handleSafeEvent(safe_.rotate(direction), nowMs);
        detents -= direction;
    }

    button_.update(nowMs);
    if (button_.takePress()) {
        handleSafeEvent(safe_.resetAttempt(), nowMs);
    }

    tones_.update(nowMs);
}

void Application::handleSafeEvent(
    SafeEvent event,
    std::uint32_t nowMs)
{
    const auto& status = safe_.status();
    char message[80] = {};

    switch (event) {
    case SafeEvent::DigitChanged:
        std::snprintf(
            message,
            sizeof(message),
            "\b%u",
            status.digit);
        logger_.log(message);
        break;
    case SafeEvent::DigitConfirmed:
        logger_.log(" 0");
        break;
    case SafeEvent::AttemptReset:
        logAttempts("RESET");
        tones_.start(
            Config::ErrorSignal,
            Config::ErrorSignalCount,
            nowMs);
        startPinEntry();
        break;
    case SafeEvent::WrongPin:
        logAttempts("WRONG PIN");
        tones_.start(
            Config::ErrorSignal,
            Config::ErrorSignalCount,
            nowMs);
        startPinEntry();
        break;
    case SafeEvent::Unlocked:
        logger_.log("\r\nACCESS GRANTED\r\n");
        servo_.setCommand(Config::ServoUnlockedDegrees);
        tones_.start(
            Config::SuccessSignal,
            Config::SuccessSignalCount,
            nowMs);
        break;
    case SafeEvent::LockedOut:
        logger_.log("\r\nLOCKED OUT - reset MCU\r\n");
        servo_.setCommand(Config::ServoLockedDegrees);
        tones_.start(
            Config::AlarmSignal,
            Config::AlarmSignalCount,
            nowMs);
        break;
    case SafeEvent::None:
        break;
    }
}

void Application::logAttempts(const char* message)
{
    char line[80] = {};
    std::snprintf(
        line,
        sizeof(line),
        "\r\n%s - attempts remaining: %u\r\n",
        message,
        safe_.status().attemptsRemaining);
    logger_.log(line);
}

void Application::startPinEntry()
{
    logger_.log("PIN: 0");
}

extern "C" void appInit()
{
    application.init();
}

extern "C" void appUpdate()
{
    application.update();
}
