#pragma once

#include <cstdint>

#include "Core/Hardware/ILedOutput.hpp"
#include "stm32f4xx_hal.h"

struct DualLedOutputConfig {
    GPIO_TypeDef* externalPort;
    std::uint16_t externalPin;
    GPIO_TypeDef* onboardPort;
    std::uint16_t onboardPin;
};

class DualLedOutput final : public ILedOutput {
public:
    explicit DualLedOutput(const DualLedOutputConfig& config);

    bool init() override;
    void set(bool on) override;

private:
    const DualLedOutputConfig config_;
};
