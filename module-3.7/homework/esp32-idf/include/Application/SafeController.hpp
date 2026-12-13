#pragma once

#include <cstddef>
#include <cstdint>

enum class SafeState {
    Entering,
    Unlocked,
    LockedOut,
};

enum class SafeEvent {
    None,
    DigitChanged,
    DigitConfirmed,
    AttemptReset,
    WrongPin,
    Unlocked,
    LockedOut,
};

struct SafeControllerConfig {
    const std::uint8_t* pin;
    std::size_t pinLength;
    std::uint8_t maximumAttempts;
};

struct SafeStatus {
    SafeState state = SafeState::Entering;
    std::size_t digitIndex = 0;
    std::uint8_t digit = 0;
    std::uint8_t attemptsRemaining = 0;
};

class SafeController {
public:
    static constexpr std::size_t MaximumPinLength = 8;

    explicit SafeController(const SafeControllerConfig& config);

    bool init();
    SafeEvent rotate(std::int8_t direction);
    SafeEvent resetAttempt();
    const SafeStatus& status() const;

private:
    SafeEvent handleDetent(std::int8_t direction);
    SafeEvent confirmDigit();
    SafeEvent failAttempt(SafeEvent event);
    void clearInput();
    bool pinMatches() const;

    SafeControllerConfig config_;
    SafeStatus status_{};
    std::uint8_t digits_[MaximumPinLength]{};
    std::int8_t direction_ = 0;
};
