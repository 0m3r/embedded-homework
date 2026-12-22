#include "Platform/Board.hpp"
#include "Stm32/Homework/Application.hpp"
#include "stm32f4xx_hal.h"

int main()
{
    Board::init();
    Stm32HomeworkApplication application;
    application.init();

    while (true) {
        application.update();
        __WFI();
    }
}
