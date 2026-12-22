#include <Arduino.h>

#include "Esp32/Uart/Application.hpp"

namespace {
Esp32UartLessonApplication application;
}

void setup()
{
    application.init();
}

void loop()
{
    application.update();
}
