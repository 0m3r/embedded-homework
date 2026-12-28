#include "Platform/Board.hpp"
#include "Stm32/I2c/Application.hpp"
#include "stm32f4xx_hal.h"

int main()
{
    Board::init();
    Stm32I2cApplication application;
    application.init();

    while (true) {
        application.update();
        __WFI();
    }
}
