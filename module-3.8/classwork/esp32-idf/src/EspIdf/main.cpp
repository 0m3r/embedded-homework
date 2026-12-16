#include "EspIdf/Application.hpp"
#include "EspIdf/Config.hpp"

#include "esp_check.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

extern "C" void app_main()
{
    static Application application;
    ESP_ERROR_CHECK(application.init());

    while (true) {
        application.update();
        vTaskDelay(pdMS_TO_TICKS(Config::UpdatePeriodMs));
    }
}
