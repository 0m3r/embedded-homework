#include "Hardware/AnalogInput.hpp"

bool AnalogInput::init()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_ADC1_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_0;
    gpio.Mode = GPIO_MODE_ANALOG;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &gpio);

    adc_.Instance = ADC1;
    adc_.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
    adc_.Init.Resolution = ADC_RESOLUTION_12B;
    adc_.Init.ScanConvMode = DISABLE;
    adc_.Init.ContinuousConvMode = DISABLE;
    adc_.Init.DiscontinuousConvMode = DISABLE;
    adc_.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
    adc_.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    adc_.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    adc_.Init.NbrOfConversion = 1;
    adc_.Init.DMAContinuousRequests = DISABLE;
    adc_.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
    if (HAL_ADC_Init(&adc_) != HAL_OK) {
        return false;
    }

    ADC_ChannelConfTypeDef channel = {};
    channel.Channel = ADC_CHANNEL_0;
    channel.Rank = 1;
    channel.SamplingTime = ADC_SAMPLETIME_84CYCLES;
    channel.Offset = 0;
    return HAL_ADC_ConfigChannel(&adc_, &channel) == HAL_OK;
}

bool AnalogInput::read(std::uint16_t& value)
{
    if (HAL_ADC_Start(&adc_) != HAL_OK) {
        return false;
    }
    if (HAL_ADC_PollForConversion(&adc_, 2) != HAL_OK) {
        HAL_ADC_Stop(&adc_);
        return false;
    }

    value = static_cast<std::uint16_t>(HAL_ADC_GetValue(&adc_));
    HAL_ADC_Stop(&adc_);
    return true;
}

std::uint16_t AnalogInput::maxCode() const
{
    return 4'095;
}

std::uint32_t AnalogInput::referenceMillivolts() const
{
    return 3'300;
}
