#include "Esp32/Hardware/Logger.hpp"

#include <Arduino.h>

void Logger::log(const char* message)
{
    Serial.println(message);
}
