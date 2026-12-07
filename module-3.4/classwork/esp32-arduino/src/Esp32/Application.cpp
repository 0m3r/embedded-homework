#include "Esp32/Application.hpp"

#include <Arduino.h>

void Application::init()
{
    Serial.begin(Config::SerialBaud);
    if (!buzzer_.init()) {
        logger_.log("ERROR: LEDC tone initialization failed");
        return;
    }

    logger_.log("ESP32-S3 Arduino tone generator: GPIO15");
    logger_.log("Playing Star Wars Main Theme excerpt");
    lastTickMs_ = millis();
    melody_.start(lastTickMs_);
    initialized_ = true;
}

void Application::update()
{
    if (!initialized_) {
        return;
    }

    const auto now = millis();
    if (now - lastTickMs_ < Config::TickPeriodMs) {
        return;
    }
    lastTickMs_ += Config::TickPeriodMs;
    melody_.update(now);
}
