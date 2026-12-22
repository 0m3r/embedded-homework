#pragma once

#include <cstdint>

#include "Core/Hardware/ILedOutput.hpp"

struct DualLedOutputConfig {
    std::uint8_t externalPin;
    std::uint8_t rgbPin;
    std::uint8_t rgbBrightness;
};

class DualLedOutput final : public ILedOutput {
public:
    explicit DualLedOutput(const DualLedOutputConfig& config);

    bool init() override;
    void set(bool on) override;

private:
    const DualLedOutputConfig config_;
};
