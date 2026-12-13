#pragma once

#include <cstdint>

#include "Core/Hardware/IButtonInput.hpp"

struct ButtonInputConfig {
    std::uint8_t pin;
    bool activeLow;
};

class ButtonInput final : public IButtonInput {
public:
    explicit ButtonInput(const ButtonInputConfig& config);

    bool init() override;
    bool isPressed() const override;

private:
    const ButtonInputConfig config_;
};
