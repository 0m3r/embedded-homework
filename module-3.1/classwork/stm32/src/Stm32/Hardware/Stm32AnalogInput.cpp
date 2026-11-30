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

bool Stm32AnalogInput::start()
{
    pending_ = false;
    return HAL_ADC_Start_IT(&adc_) == HAL_OK;
}

void Stm32AnalogInput::onConversionComplete()
{
    latestRaw_ = static_cast<std::uint16_t>(HAL_ADC_GetValue(&adc_));
    pending_ = true;
}

std::uint16_t Stm32AnalogInput::maxCode() const
{
    return MaxCode;
}

std::uint32_t Stm32AnalogInput::referenceMillivolts() const
{
    return referenceMillivolts_;
}
