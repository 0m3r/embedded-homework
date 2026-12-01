#include "Esp32/Application.hpp"

#include <Arduino.h>

void Application::init()
{
    Serial.begin(Config::SerialBaud);
    input_.init();
    led_.init();

    Serial.println(
        "ESP32-S3 LDR ready: GPIO4 ADC1, SMA16, LED GPIO15");
}

void Application::update()
{
    const auto now = millis();

    if (now - lastSampleMs_ >= Config::SamplePeriodMs) {
        lastSampleMs_ = now;

        LdrReading reading = {};
        if (ldr_.update(reading)) {
            latest_ = reading;
            apply(reading);
            hasReading_ = true;
        }
    }

    if (hasReading_ && now - lastReportMs_ >= Config::ReportPeriodMs) {
        lastReportMs_ = now;
        report(latest_);
    }
}

void Application::apply(const LdrReading& reading)
{
    if (!hasReading_ || reading.stateChanged) {
        led_.set(reading.dark);
    }
}

void Application::report(const LdrReading& reading) const
{
    Serial.printf(
        "RAW=%4u SMA=%4u MV=%4lu LIGHT=%3lu%% STATE=%s LED=%s\n",
        reading.analog.raw,
        reading.analog.averageRaw,
        static_cast<unsigned long>(reading.analog.millivolts),
        static_cast<unsigned long>(reading.lightPercent),
        reading.dark ? "DARK" : "LIGHT",
        led_.isOn() ? "ON" : "OFF");
}
