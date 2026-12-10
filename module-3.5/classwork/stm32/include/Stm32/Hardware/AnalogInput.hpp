#pragma once

#include "Core/Analog/IAnalogInput.hpp"
#include "stm32f4xx_hal.h"

class AnalogInput final : public IAnalogInput {
public:
    bool init();
    bool read(std::uint16_t& value) override;
    std::uint16_t maxCode() const override;
    std::uint32_t referenceMillivolts() const override;

private:
    ADC_HandleTypeDef adc_{};
};
