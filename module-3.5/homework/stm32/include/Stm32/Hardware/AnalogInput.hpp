#pragma once

#include <cstdint>

#include "Core/Analog/IAnalogInput.hpp"
#include "Core/Analog/VrefCalibration.hpp"
#include "stm32f4xx_hal.h"

class AnalogInput final : public IAnalogInput {
public:
    bool init();
    bool start();
    bool read(std::uint16_t& raw) override;
    std::uint16_t maxCode() const override;
    std::uint32_t referenceMillivolts() const override;
    std::uint16_t vrefRaw() const;

    static void irqHandler();
    static void conversionCompleteCallback(ADC_HandleTypeDef* adc);
    static void injectedConversionCompleteCallback(ADC_HandleTypeDef* adc);

private:
    static constexpr std::uint16_t MaxCode = 4'095;
    static constexpr std::uint32_t VrefAverageWindow = 8;

    void onConversionComplete();
    void onInjectedConversionComplete();

    static AnalogInput* active_;
    ADC_HandleTypeDef adc_{};
    volatile std::uint16_t latestRaw_ = 0;
    volatile bool pending_ = false;
    VrefCalibration<VrefAverageWindow> vrefCalibration_{
        *VREFINT_CAL_ADDR,
        VREFINT_CAL_VREF};
};
