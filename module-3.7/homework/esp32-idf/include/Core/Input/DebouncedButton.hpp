#pragma once

#include <cstdint>

#include "Core/Hardware/IButtonInput.hpp"

class DebouncedButton {
public:
    DebouncedButton(
        IButtonInput& input,
        std::uint32_t debounceMs);

    bool init(std::uint32_t nowMs);
    void update(std::uint32_t nowMs);
    bool takePress();

private:
    IButtonInput& input_;
    const std::uint32_t debounceMs_;
    std::uint32_t rawChangedMs_ = 0;
    bool rawPressed_ = false;
    bool stablePressed_ = false;
    bool pressPending_ = false;
};
