#include <Arduino.h>

#include "Esp32/Homework/Application.hpp"

namespace {
Esp32HomeworkApplication application;
}

void setup()
{
    application.init();
}

void loop()
{
    application.update();
}
