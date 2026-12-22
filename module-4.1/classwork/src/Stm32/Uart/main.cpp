#include "Platform/Board.hpp"
#include "Stm32/Uart/Application.hpp"
#include "stm32f4xx_hal.h"

int main()
{
    Board::init();
    UartLessonApplication application;
    application.init();

    while (true) {
        application.update();
        __WFI();
    }
}
