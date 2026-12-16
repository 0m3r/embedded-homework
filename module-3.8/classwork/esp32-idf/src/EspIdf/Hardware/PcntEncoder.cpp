#include "EspIdf/Hardware/PcntEncoder.hpp"

#include <cstdlib>

PcntEncoder::PcntEncoder(const PcntEncoderConfig& config)
    : config_(config)
{
}

bool PcntEncoder::init()
{
    if (!GPIO_IS_VALID_GPIO(config_.pinA) ||
        !GPIO_IS_VALID_GPIO(config_.pinB) ||
        config_.pinA == config_.pinB ||
        config_.lowLimit >= 0 ||
        config_.highLimit <= 0 ||
        config_.lowLimit >= config_.highLimit) {
        return false;
    }

    pcnt_unit_config_t unitConfig = {};
    unitConfig.group_id = -1;
    unitConfig.clk_src = PCNT_CLK_SRC_DEFAULT;
    unitConfig.low_limit = config_.lowLimit;
    unitConfig.high_limit = config_.highLimit;
    if (pcnt_new_unit(&unitConfig, &unit_) != ESP_OK) {
        return false;
    }

    if (config_.maximumGlitchNanoseconds != 0) {
        pcnt_glitch_filter_config_t filter = {};
        filter.max_glitch_ns = config_.maximumGlitchNanoseconds;
        if (pcnt_unit_set_glitch_filter(unit_, &filter) != ESP_OK) {
            return false;
        }
    }

    if (!configureChannels() ||
        gpio_set_pull_mode(config_.pinA, GPIO_PULLUP_ONLY) != ESP_OK ||
        gpio_set_pull_mode(config_.pinB, GPIO_PULLUP_ONLY) != ESP_OK ||
        pcnt_unit_enable(unit_) != ESP_OK ||
        pcnt_unit_clear_count(unit_) != ESP_OK ||
        pcnt_unit_start(unit_) != ESP_OK) {
        return false;
    }

    lastCount_ = 0;
    return true;
}

std::int32_t PcntEncoder::readDelta()
{
    int count = 0;
    if (pcnt_unit_get_count(unit_, &count) != ESP_OK) {
        return 0;
    }

    auto delta = static_cast<std::int32_t>(count) - lastCount_;
    lastCount_ = count;

    const auto range =
        static_cast<std::int64_t>(config_.highLimit) -
        config_.lowLimit + 1;
    if (std::llabs(static_cast<long long>(delta)) > range / 4) {
        delta = 0;
    }
    return config_.reverse ? -delta : delta;
}

bool PcntEncoder::configureChannels()
{
    pcnt_chan_config_t channelAConfig = {};
    channelAConfig.edge_gpio_num = config_.pinA;
    channelAConfig.level_gpio_num = config_.pinB;
    pcnt_chan_config_t channelBConfig = {};
    channelBConfig.edge_gpio_num = config_.pinB;
    channelBConfig.level_gpio_num = config_.pinA;
    if (pcnt_new_channel(unit_, &channelAConfig, &channelA_) != ESP_OK ||
        pcnt_new_channel(unit_, &channelBConfig, &channelB_) != ESP_OK) {
        return false;
    }

    return
        pcnt_channel_set_edge_action(
            channelA_,
            PCNT_CHANNEL_EDGE_ACTION_DECREASE,
            PCNT_CHANNEL_EDGE_ACTION_INCREASE) == ESP_OK &&
        pcnt_channel_set_level_action(
            channelA_,
            PCNT_CHANNEL_LEVEL_ACTION_KEEP,
            PCNT_CHANNEL_LEVEL_ACTION_INVERSE) == ESP_OK &&
        pcnt_channel_set_edge_action(
            channelB_,
            PCNT_CHANNEL_EDGE_ACTION_INCREASE,
            PCNT_CHANNEL_EDGE_ACTION_DECREASE) == ESP_OK &&
        pcnt_channel_set_level_action(
            channelB_,
            PCNT_CHANNEL_LEVEL_ACTION_KEEP,
            PCNT_CHANNEL_LEVEL_ACTION_INVERSE) == ESP_OK;
}
