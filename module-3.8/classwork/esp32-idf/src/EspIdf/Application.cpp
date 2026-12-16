#include "EspIdf/Application.hpp"

#include <cstdio>

esp_err_t Application::init()
{
    if (!servo_.init() || !controller_.init()) {
        return ESP_FAIL;
    }

    logger_.log(
        "Encoder servo: GPIO4 CLK, GPIO5 DT, PCNT quadrature X4\r\n");
    logger_.log(
        "SG90: GPIO18, LEDC 50 Hz, 4 counts/detent, 5 deg/detent\r\n");
    logHeader();
    logStatus();
    return ESP_OK;
}

void Application::update()
{
    if (controller_.update()) {
        logStatus();
    }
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
