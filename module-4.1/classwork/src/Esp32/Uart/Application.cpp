#include "Esp32/Uart/Application.hpp"

bool Esp32UartLessonApplication::init()
{
    initialized_ = controller_.init();
    return initialized_;
}

void Esp32UartLessonApplication::update()
{
    if (initialized_) {
        controller_.update();
    }
}
