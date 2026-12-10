#include "Esp32/Application.hpp"

#include <Arduino.h>
#include <cstdio>

void Application::init()
{
    Serial.begin(Config::SerialBaud);
    analogInput_.init();
    if (!servo_.init() || !controller_.init()) {
        logger_.log("ERROR: servo initialization failed");
        return;
    }

    logger_.log("SG90 control: GPIO4 ADC, GPIO16 LEDC PWM");
    logger_.log("1:1 angle, shared range 0..180 deg, pot travel 270 deg");
    logHeader();
    lastUpdateMs_ = millis();
    initialized_ = true;
}

void Application::update()
{
    if (!initialized_) {
        return;
    }

    const auto now = millis();
    if (now - lastUpdateMs_ < Config::UpdatePeriodMs) {
        return;
    }
    lastUpdateMs_ += Config::UpdatePeriodMs;

    if (controller_.update()) {
        logStatus();
    }
}

void Application::logHeader()
{
    logger_.log(" RAW | AVG8 | POT deg | SERVO deg | PULSE us");
    logger_.log("-----+------+---------+-----------+---------");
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
        "%4u | %4u | %7u | %9d | %7u",
        status.raw,
        status.averageRaw,
        status.potentiometerAngleDegrees,
        status.command,
        status.pulseUs);
    logger_.log(message);
    ++loggedRows_;
}
