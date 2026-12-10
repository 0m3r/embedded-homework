#include "EspIdf/Application.hpp"

#include <cstdio>

esp_err_t Application::init()
{
    auto result = analogInput_.init();
    if (result != ESP_OK) {
        return result;
    }
    if (!servo_.init() || !controller_.init()) {
        return ESP_FAIL;
    }

    logger_.log("SG90 control: GPIO4 ADC, GPIO16 LEDC PWM");
    logger_.log("1:1 angle, shared range 0..180 deg, pot travel 270 deg");
    logHeader();

    const esp_timer_create_args_t timerArgs{
        &Application::onTick,
        this,
        ESP_TIMER_TASK,
        "servo_update",
        true};
    result = esp_timer_create(&timerArgs, &updateTimer_);
    if (result != ESP_OK) {
        return result;
    }
    return esp_timer_start_periodic(
        updateTimer_,
        Config::UpdatePeriodMs * 1'000U);
}

void Application::onTick(void* context)
{
    static_cast<Application*>(context)->update();
}

void Application::update()
{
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
