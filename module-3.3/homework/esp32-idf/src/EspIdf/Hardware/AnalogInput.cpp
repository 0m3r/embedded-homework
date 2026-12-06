#include "EspIdf/Hardware/AnalogInput.hpp"

#include "esp_adc/adc_cali_scheme.h"

AnalogInput::AnalogInput(
    adc_channel_t channel,
    std::uint32_t referenceMillivolts)
    : channel_(channel),
      referenceMillivolts_(referenceMillivolts)
{
}

AnalogInput::~AnalogInput()
{
    if (calibrationHandle_ != nullptr) {
        adc_cali_delete_scheme_curve_fitting(calibrationHandle_);
    }
    if (handle_ != nullptr) {
        adc_oneshot_del_unit(handle_);
    }
}

esp_err_t AnalogInput::init()
{
    adc_oneshot_unit_init_cfg_t unitConfig = {};
    unitConfig.unit_id = ADC_UNIT_1;
    unitConfig.ulp_mode = ADC_ULP_MODE_DISABLE;

    auto result = adc_oneshot_new_unit(&unitConfig, &handle_);
    if (result != ESP_OK) {
        return result;
    }

    adc_oneshot_chan_cfg_t channelConfig = {};
    channelConfig.atten = ADC_ATTEN_DB_12;
    channelConfig.bitwidth = ADC_BITWIDTH_12;
    result = adc_oneshot_config_channel(
        handle_,
        channel_,
        &channelConfig);
    if (result != ESP_OK) {
        adc_oneshot_del_unit(handle_);
        handle_ = nullptr;
        return result;
    }

    adc_cali_curve_fitting_config_t calibrationConfig = {};
    calibrationConfig.unit_id = ADC_UNIT_1;
    calibrationConfig.chan = channel_;
    calibrationConfig.atten = ADC_ATTEN_DB_12;
    calibrationConfig.bitwidth = ADC_BITWIDTH_12;
    result = adc_cali_create_scheme_curve_fitting(
        &calibrationConfig,
        &calibrationHandle_);
    if (result != ESP_OK) {
        adc_oneshot_del_unit(handle_);
        handle_ = nullptr;
    }
    return result;
}

bool AnalogInput::read(std::uint16_t& raw)
{
    int value = 0;
    const auto result = adc_oneshot_read(handle_, channel_, &value);
    if (result == ESP_OK) {
        raw = static_cast<std::uint16_t>(value);
    }
    return result == ESP_OK;
}

bool AnalogInput::readCalibrated(
    std::uint16_t& raw,
    std::uint32_t& millivolts)
{
    int rawValue = 0;
    if (adc_oneshot_read(handle_, channel_, &rawValue) != ESP_OK) {
        return false;
    }

    int voltage = 0;
    if (adc_cali_raw_to_voltage(
            calibrationHandle_,
            rawValue,
            &voltage) != ESP_OK) {
        return false;
    }

    raw = static_cast<std::uint16_t>(rawValue);
    millivolts = static_cast<std::uint32_t>(voltage);
    return true;
}

std::uint16_t AnalogInput::maxCode() const
{
    return 4'095;
}

std::uint32_t AnalogInput::referenceMillivolts() const
{
    return referenceMillivolts_;
}
