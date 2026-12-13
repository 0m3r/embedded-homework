#include "Application/Application.hpp"
#include "Platform/Board.hpp"
#include "stm32f4xx_hal.h"

int main()
{
    Board::init();
    appInit();

    while (true) {
        appUpdate();
        __WFI();
    }
}
