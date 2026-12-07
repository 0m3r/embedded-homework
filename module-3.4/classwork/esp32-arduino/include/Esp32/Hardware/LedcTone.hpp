#pragma once

#include <cstdint>

#include "Core/Audio/IToneOutput.hpp"

struct LedcToneConfig {
    std::uint8_t pin;
    std::uint8_t channel;
    std::uint8_t resolutionBits;
    std::uint32_t initialFrequencyHz;
};

class LedcTone final : public IToneOutput {
public:
    explicit LedcTone(const LedcToneConfig& config);

    bool init() override;
    void setFrequency(std::uint32_t frequencyHz) override;
    void stop() override;

private:
    const LedcToneConfig config_;
};
