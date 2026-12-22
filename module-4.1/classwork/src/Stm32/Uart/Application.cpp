#include "Stm32/Uart/Application.hpp"

extern "C" void Error_Handler();

void UartLessonApplication::init()
{
    if (!controller_.init()) {
        Error_Handler();
    }
}

void UartLessonApplication::update()
{
    controller_.update();
}
