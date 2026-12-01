#include "Platform/Board.hpp"

#include "Stm32/Config.hpp"
#include "stm32f4xx_hal.h"
#include "usb_device.h"

extern "C" PCD_HandleTypeDef hpcd_USB_OTG_FS;

namespace {
ADC_HandleTypeDef adcHandle;
TIM_HandleTypeDef sampleTimerHandle;
UART_HandleTypeDef uartHandle;

void systemClockInit()
{
    RCC_OscInitTypeDef oscillator = {};
    RCC_ClkInitTypeDef clocks = {};

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    oscillator.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    oscillator.HSEState = RCC_HSE_ON;
    oscillator.PLL.PLLState = RCC_PLL_ON;
    oscillator.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    oscillator.PLL.PLLM = 25;
    oscillator.PLL.PLLN = 192;
    oscillator.PLL.PLLP = RCC_PLLP_DIV2;
    oscillator.PLL.PLLQ = 4;
    if (HAL_RCC_OscConfig(&oscillator) != HAL_OK) {
        Error_Handler();
    }

    clocks.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK |
                       RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clocks.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    clocks.AHBCLKDivider = RCC_SYSCLK_DIV1;
    clocks.APB1CLKDivider = RCC_HCLK_DIV2;
    clocks.APB2CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&clocks, FLASH_LATENCY_3) != HAL_OK) {
        Error_Handler();
    }
}

void adcInit()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_ADC1_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_0;
    gpio.Mode = GPIO_MODE_ANALOG;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &gpio);

    gpio.Pin = GPIO_PIN_1;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &gpio);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);

    adcHandle.Instance = ADC1;
    adcHandle.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
    adcHandle.Init.Resolution = ADC_RESOLUTION_12B;
    adcHandle.Init.ScanConvMode = DISABLE;
    adcHandle.Init.ContinuousConvMode = DISABLE;
    adcHandle.Init.DiscontinuousConvMode = DISABLE;
    adcHandle.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
    adcHandle.Init.ExternalTrigConv = ADC_EXTERNALTRIGCONV_T2_TRGO;
    adcHandle.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    adcHandle.Init.NbrOfConversion = 1;
    adcHandle.Init.DMAContinuousRequests = DISABLE;
    adcHandle.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
    if (HAL_ADC_Init(&adcHandle) != HAL_OK) {
        Error_Handler();
    }

    ADC_ChannelConfTypeDef channel = {};
    channel.Channel = ADC_CHANNEL_0;
    channel.Rank = 1;
    channel.SamplingTime = ADC_SAMPLETIME_480CYCLES;
    channel.Offset = 0;
    if (HAL_ADC_ConfigChannel(&adcHandle, &channel) != HAL_OK) {
        Error_Handler();
    }

    HAL_NVIC_SetPriority(ADC_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(ADC_IRQn);
}

void sampleTimerInit()
{
    __HAL_RCC_TIM2_CLK_ENABLE();

    const auto timerClockHz = HAL_RCC_GetPCLK1Freq() * 2U;
    constexpr std::uint32_t CounterFrequencyHz = 10'000;

    sampleTimerHandle.Instance = TIM2;
    sampleTimerHandle.Init.Prescaler =
        timerClockHz / CounterFrequencyHz - 1U;
    sampleTimerHandle.Init.CounterMode = TIM_COUNTERMODE_UP;
    sampleTimerHandle.Init.Period =
        CounterFrequencyHz / Config::SampleFrequencyHz - 1U;
    sampleTimerHandle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    sampleTimerHandle.Init.AutoReloadPreload =
        TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&sampleTimerHandle) != HAL_OK) {
        Error_Handler();
    }

    TIM_MasterConfigTypeDef master = {};
    master.MasterOutputTrigger = TIM_TRGO_UPDATE;
    master.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(
            &sampleTimerHandle,
            &master) != HAL_OK) {
        Error_Handler();
    }

    __HAL_TIM_CLEAR_FLAG(&sampleTimerHandle, TIM_FLAG_UPDATE);
}

void uartInit()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_2;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_PULLUP;
    gpio.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    gpio.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &gpio);

    uartHandle.Instance = USART2;
    uartHandle.Init.BaudRate = 115'200;
    uartHandle.Init.WordLength = UART_WORDLENGTH_8B;
    uartHandle.Init.StopBits = UART_STOPBITS_1;
    uartHandle.Init.Parity = UART_PARITY_NONE;
    uartHandle.Init.Mode = UART_MODE_TX;
    uartHandle.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    uartHandle.Init.OverSampling = UART_OVERSAMPLING_16;
    if (HAL_UART_Init(&uartHandle) != HAL_OK) {
        Error_Handler();
    }
}
}

void Board::init()
{
    HAL_Init();
    systemClockInit();
    adcInit();
    sampleTimerInit();
    uartInit();
    MX_USB_DEVICE_Init();
}

bool Board::startSampling()
{
    __HAL_TIM_SET_COUNTER(&sampleTimerHandle, 0);
    __HAL_TIM_CLEAR_FLAG(&sampleTimerHandle, TIM_FLAG_UPDATE);
    return HAL_TIM_Base_Start(&sampleTimerHandle) == HAL_OK;
}

ADC_HandleTypeDef& Board::adc()
{
    return adcHandle;
}

UART_HandleTypeDef& Board::uart()
{
    return uartHandle;
}

extern "C" void SysTick_Handler()
{
    HAL_IncTick();
}

extern "C" void OTG_FS_IRQHandler()
{
    HAL_PCD_IRQHandler(&hpcd_USB_OTG_FS);
}

extern "C" void ADC_IRQHandler()
{
    HAL_ADC_IRQHandler(&adcHandle);
}

extern "C" void Error_Handler()
{
    __disable_irq();
    while (true) {}
}
