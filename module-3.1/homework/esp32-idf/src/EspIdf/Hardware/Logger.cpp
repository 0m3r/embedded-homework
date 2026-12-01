#include "EspIdf/Hardware/Logger.hpp"

#include "esp_log.h"

Logger::Logger(const char* tag)
    : tag_(tag)
{
}

void Logger::log(const char* message)
{
    ESP_LOGI(tag_, "%s", message);
}
