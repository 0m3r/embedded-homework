#pragma once

#include <cstdint>

#include "Core/Analog/IAnalogInput.hpp"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_err.h"

class AnalogInput final : public IAnalogInput {
public:
    AnalogInput(
        adc_channel_t channel,
        std::uint32_t referenceMillivolts);
    ~AnalogInput();

    AnalogInput(const AnalogInput&) = delete;
    AnalogInput& operator=(const AnalogInput&) = delete;

    esp_err_t init();
    bool read(std::uint16_t& raw) override;
    bool readCalibrated(
        std::uint16_t& raw,
        std::uint32_t& millivolts);
    std::uint16_t maxCode() const override;
    std::uint32_t referenceMillivolts() const override;

private:
    const adc_channel_t channel_;
    const std::uint32_t referenceMillivolts_;
    adc_oneshot_unit_handle_t handle_ = nullptr;
    adc_cali_handle_t calibrationHandle_ = nullptr;
};
