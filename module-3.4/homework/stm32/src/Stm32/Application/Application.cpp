#include "Application/Application.hpp"

#include "stm32f4xx_hal.h"

extern "C" void Error_Handler();

namespace {
Application application;
}

void Application::init()
{
    if (!logger_.init() ||
        !buzzer_.init()) {
        Error_Handler();
    }

    logger_.log(
        "STM32 tone generator: PA1 TIM2_CH2, PA2 UART\r\n");
    logger_.log("Playing Imperial March excerpt\r\n");
    melody_.start(HAL_GetTick());
}

void Application::update()
{
    melody_.update(HAL_GetTick());
    logger_.update();
}

extern "C" void appInit()
{
    application.init();
}

extern "C" void appUpdate()
{
    application.update();
}
