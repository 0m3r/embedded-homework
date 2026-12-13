#pragma once

#include <cstddef>
#include <cstdint>

#include "Core/Audio/IToneOutput.hpp"
#include "Core/Audio/Note.hpp"

class ToneSequence {
public:
    ToneSequence(
        IToneOutput& output,
        std::uint32_t gapMs);

    bool init();
    void start(
        const Note* notes,
        std::size_t noteCount,
        std::uint32_t nowMs);
    void update(std::uint32_t nowMs);
    void stop();

private:
    enum class Phase {
        Stopped,
        Note,
        Gap,
    };

    void beginNote(std::uint32_t nowMs);

    IToneOutput& output_;
    const std::uint32_t gapMs_;
    const Note* notes_ = nullptr;
    std::size_t noteCount_ = 0;
    std::size_t noteIndex_ = 0;
    std::uint32_t phaseStartedMs_ = 0;
    Phase phase_ = Phase::Stopped;
};
