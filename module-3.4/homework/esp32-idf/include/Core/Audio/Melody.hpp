#pragma once

#include <cstddef>
#include <cstdint>

#include "Core/Audio/Buzzer.hpp"
#include "Core/Audio/Note.hpp"

class Melody {
public:
    Melody(
        Buzzer& buzzer,
        const Note* notes,
        std::size_t noteCount,
        std::uint32_t gapMs,
        std::uint32_t repeatDelayMs);

    void start(std::uint32_t nowMs);
    void stop();
    void update(std::uint32_t nowMs);
    bool isPlaying() const;

private:
    enum class Phase {
        Stopped,
        Note,
        Gap,
        RepeatDelay
    };

    void beginNote(std::uint32_t nowMs);
    bool phaseElapsed(std::uint32_t nowMs) const;

    Buzzer& buzzer_;
    const Note* notes_;
    const std::size_t noteCount_;
    const std::uint32_t gapMs_;
    const std::uint32_t repeatDelayMs_;
    std::size_t noteIndex_ = 0;
    std::uint32_t phaseStartedMs_ = 0;
    std::uint32_t phaseDurationMs_ = 0;
    Phase phase_ = Phase::Stopped;
};
