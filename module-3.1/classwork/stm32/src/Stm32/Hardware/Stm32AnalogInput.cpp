#include "Hardware/Stm32AnalogInput.hpp"

Stm32AnalogInput::Stm32AnalogInput(
    ADC_HandleTypeDef& adc,
    std::uint32_t referenceMillivolts)
    : adc_(adc),
      referenceMillivolts_(referenceMillivolts)
{
}

bool Stm32AnalogInput::read(std::uint16_t& raw)
{
    if (HAL_ADC_Start(&adc_) != HAL_OK) {
        return false;
    }

    if (HAL_ADC_PollForConversion(&adc_, 10) != HAL_OK) {
        HAL_ADC_Stop(&adc_);
        return false;
    }

    raw = static_cast<std::uint16_t>(HAL_ADC_GetValue(&adc_));
    return HAL_ADC_Stop(&adc_) == HAL_OK;
}

std::uint16_t Stm32AnalogInput::maxCode() const
{
    return MaxCode;
}

std::uint32_t Stm32AnalogInput::referenceMillivolts() const
{
    return referenceMillivolts_;
}
