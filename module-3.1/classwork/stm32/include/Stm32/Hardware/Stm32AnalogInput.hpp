#pragma once

#include <cstdint>

#include "Core/Analog/IAnalogInput.hpp"
#include "stm32f4xx_hal.h"

class Stm32AnalogInput final : public IAnalogInput {
public:
    Stm32AnalogInput(
        ADC_HandleTypeDef& adc,
        std::uint32_t referenceMillivolts);

    bool read(std::uint16_t& raw) override;
    std::uint16_t maxCode() const override;
    std::uint32_t referenceMillivolts() const override;

private:
    static constexpr std::uint16_t MaxCode = 4'095;

    ADC_HandleTypeDef& adc_;
    const std::uint32_t referenceMillivolts_;
};
