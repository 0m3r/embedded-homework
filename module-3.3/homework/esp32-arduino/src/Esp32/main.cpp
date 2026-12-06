#include <Arduino.h>

#include "Esp32/Application.hpp"

namespace {
Application application;
}

void setup()
{
    application.init();
}

void loop()
{
    application.update();
}
