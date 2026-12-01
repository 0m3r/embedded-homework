#include "Hardware/AnalogInput.hpp"

AnalogInput* AnalogInput::active_ = nullptr;

AnalogInput::AnalogInput(std::uint32_t referenceMillivolts)
    : referenceMillivolts_(referenceMillivolts)
{
}

bool AnalogInput::init()
{
    if (active_ != nullptr && active_ != this) {
        return false;
    }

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
    adc_.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
    adc_.Init.ExternalTrigConv = ADC_EXTERNALTRIGCONV_T2_TRGO;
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
    channel.SamplingTime = ADC_SAMPLETIME_480CYCLES;
    channel.Offset = 0;
    if (HAL_ADC_ConfigChannel(&adc_, &channel) != HAL_OK) {
        return false;
    }

    active_ = this;
    HAL_NVIC_SetPriority(ADC_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(ADC_IRQn);
    return true;
}

bool AnalogInput::read(std::uint16_t& raw)
{
    const auto interruptState = __get_PRIMASK();
    __disable_irq();

    if (!pending_) {
        __set_PRIMASK(interruptState);
        return false;
    }

    raw = latestRaw_;
    pending_ = false;
    __set_PRIMASK(interruptState);
    return true;
}

bool AnalogInput::start()
{
    pending_ = false;
    return HAL_ADC_Start_IT(&adc_) == HAL_OK;
}

void AnalogInput::irqHandler()
{
    if (active_ != nullptr) {
        HAL_ADC_IRQHandler(&active_->adc_);
    }
}

void AnalogInput::conversionCompleteCallback(ADC_HandleTypeDef* adc)
{
    if (active_ != nullptr && adc == &active_->adc_) {
        active_->onConversionComplete();
    }
}

void AnalogInput::onConversionComplete()
{
    latestRaw_ = static_cast<std::uint16_t>(HAL_ADC_GetValue(&adc_));
    pending_ = true;
}

extern "C" void ADC_IRQHandler()
{
    AnalogInput::irqHandler();
}

extern "C" void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* adc)
{
    AnalogInput::conversionCompleteCallback(adc);
}

std::uint16_t AnalogInput::maxCode() const
{
    return MaxCode;
}

std::uint32_t AnalogInput::referenceMillivolts() const
{
    return referenceMillivolts_;
}
