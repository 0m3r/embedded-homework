#include "Stm32/Homework/Application.hpp"

#include "stm32f4xx_hal.h"

extern "C" void Error_Handler();

void Stm32HomeworkApplication::init()
{
    if (!controller_.init(HAL_GetTick())) {
        Error_Handler();
    }
}

void Stm32HomeworkApplication::update()
{
    controller_.update(HAL_GetTick());
}
