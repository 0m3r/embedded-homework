#include "Core/Input/DebouncedButton.hpp"

DebouncedButton::DebouncedButton(
    IButtonInput& input,
    std::uint32_t debounceMs)
    : input_(input),
      debounceMs_(debounceMs)
{
}

bool DebouncedButton::init(std::uint32_t nowMs)
{
    if (debounceMs_ == 0 || !input_.init()) {
        return false;
    }

    rawPressed_ = input_.isPressed();
    stablePressed_ = rawPressed_;
    rawChangedMs_ = nowMs;
    pressPending_ = false;
    return true;
}

void DebouncedButton::update(std::uint32_t nowMs)
{
    const auto pressed = input_.isPressed();
    if (pressed != rawPressed_) {
        rawPressed_ = pressed;
        rawChangedMs_ = nowMs;
    }

    if (rawPressed_ == stablePressed_ ||
        nowMs - rawChangedMs_ < debounceMs_) {
        return;
    }

    stablePressed_ = rawPressed_;
    if (stablePressed_) {
        pressPending_ = true;
    }
}

bool DebouncedButton::takePress()
{
    const auto pressed = pressPending_;
    pressPending_ = false;
    return pressed;
}
