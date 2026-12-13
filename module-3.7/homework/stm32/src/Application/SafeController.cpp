#include "Application/SafeController.hpp"

SafeController::SafeController(
    const SafeControllerConfig& config)
    : config_(config)
{
}

bool SafeController::init()
{
    if (config_.pin == nullptr ||
        config_.pinLength == 0 ||
        config_.pinLength > MaximumPinLength ||
        config_.maximumAttempts == 0) {
        return false;
    }
    for (std::size_t index = 0;
         index < config_.pinLength;
         ++index) {
        if (config_.pin[index] > 9) {
            return false;
        }
    }

    status_.state = SafeState::Entering;
    status_.attemptsRemaining = config_.maximumAttempts;
    clearInput();
    return true;
}

SafeEvent SafeController::rotate(std::int8_t direction)
{
    if (status_.state != SafeState::Entering ||
        direction == 0) {
        return SafeEvent::None;
    }
    return handleDetent(direction > 0 ? 1 : -1);
}

SafeEvent SafeController::resetAttempt()
{
    if (status_.state != SafeState::Entering) {
        return SafeEvent::None;
    }
    return failAttempt(SafeEvent::AttemptReset);
}

const SafeStatus& SafeController::status() const
{
    return status_;
}

SafeEvent SafeController::handleDetent(
    std::int8_t direction)
{
    if (direction_ == 0) {
        direction_ = direction;
    } else if (direction != direction_) {
        direction_ = direction;
        return confirmDigit();
    }

    auto& digit = digits_[status_.digitIndex];
    digit = static_cast<std::uint8_t>((digit + 1U) % 10U);
    status_.digit = digit;
    return SafeEvent::DigitChanged;
}

SafeEvent SafeController::confirmDigit()
{
    if (status_.digitIndex + 1U < config_.pinLength) {
        ++status_.digitIndex;
        status_.digit = digits_[status_.digitIndex];
        return SafeEvent::DigitConfirmed;
    }

    if (pinMatches()) {
        status_.state = SafeState::Unlocked;
        return SafeEvent::Unlocked;
    }
    return failAttempt(SafeEvent::WrongPin);
}

SafeEvent SafeController::failAttempt(SafeEvent event)
{
    if (status_.attemptsRemaining > 0) {
        --status_.attemptsRemaining;
    }
    if (status_.attemptsRemaining == 0) {
        status_.state = SafeState::LockedOut;
        return SafeEvent::LockedOut;
    }

    clearInput();
    return event;
}

void SafeController::clearInput()
{
    for (auto& digit : digits_) {
        digit = 0;
    }
    status_.digitIndex = 0;
    status_.digit = 0;
    direction_ = 0;
}

bool SafeController::pinMatches() const
{
    for (std::size_t index = 0;
         index < config_.pinLength;
         ++index) {
        if (digits_[index] != config_.pin[index]) {
            return false;
        }
    }
    return true;
}
