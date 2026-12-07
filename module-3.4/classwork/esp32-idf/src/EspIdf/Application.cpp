#include "EspIdf/Application.hpp"

esp_err_t Application::init()
{
    if (!buzzer_.init()) {
        return ESP_FAIL;
    }

    melody_.start(
        static_cast<std::uint32_t>(esp_timer_get_time() / 1'000));

    const esp_timer_create_args_t timerArgs{
        &Application::onTick,
        this,
        ESP_TIMER_TASK,
        "melody_tick",
        true};
    auto result = esp_timer_create(&timerArgs, &tickTimer_);
    if (result != ESP_OK) {
        return result;
    }
    result = esp_timer_start_periodic(
        tickTimer_,
        Config::TickPeriodMs * 1'000U);
    if (result != ESP_OK) {
        return result;
    }

    logger_.log("ESP32-S3 ESP-IDF tone generator: GPIO15");
    logger_.log("Playing Imperial March excerpt");
    return ESP_OK;
}

void Application::onTick(void* context)
{
    static_cast<Application*>(context)->update();
}

void Application::update()
{
    melody_.update(
        static_cast<std::uint32_t>(esp_timer_get_time() / 1'000));
}
