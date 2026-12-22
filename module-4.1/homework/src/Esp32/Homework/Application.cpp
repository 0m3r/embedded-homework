#include "Esp32/Homework/Application.hpp"

#include <Arduino.h>

bool Esp32HomeworkApplication::init()
{
    Serial.begin(115'200);
    initialized_ = controller_.init(millis());
    logger_.log(initialized_
        ? "homework ready\r\n"
        : "homework init failed\r\n");
    return initialized_;
}

void Esp32HomeworkApplication::update()
{
    if (initialized_) {
        controller_.update(millis());
    }
}
