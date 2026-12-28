#include "Stm32/I2c/Application.hpp"

#include "stm32f4xx_hal.h"

extern "C" void Error_Handler();

void Stm32I2cApplication::init()
{
    if (!scanner_.init(HAL_GetTick())) {
        Error_Handler();
    }
}

void Stm32I2cApplication::update()
{
    scanner_.update(HAL_GetTick());
}
