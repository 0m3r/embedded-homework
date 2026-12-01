#pragma once

#include <cstdint>

#include "Core/Analog/IAnalogInput.hpp"
#include "esp_adc/adc_oneshot.h"
#include "esp_err.h"

class AdcOneshot final : public IAnalogInput {
public:
    AdcOneshot(
        adc_channel_t channel,
        std::uint32_t referenceMillivolts);
    ~AdcOneshot();

    AdcOneshot(const AdcOneshot&) = delete;
    AdcOneshot& operator=(const AdcOneshot&) = delete;

    esp_err_t init();
    bool read(std::uint16_t& raw) override;
    std::uint16_t maxCode() const override;
    std::uint32_t referenceMillivolts() const override;

private:
    const adc_channel_t channel_;
    const std::uint32_t referenceMillivolts_;
    adc_oneshot_unit_handle_t handle_ = nullptr;
};
