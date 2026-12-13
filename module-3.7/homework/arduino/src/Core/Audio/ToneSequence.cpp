#include "Core/Audio/ToneSequence.hpp"

ToneSequence::ToneSequence(
    IToneOutput& output,
    std::uint32_t gapMs)
    : output_(output),
      gapMs_(gapMs)
{
}

bool ToneSequence::init()
{
    return output_.init();
}

void ToneSequence::start(
    const Note* notes,
    std::size_t noteCount,
    std::uint32_t nowMs)
{
    notes_ = notes;
    noteCount_ = noteCount;
    noteIndex_ = 0;
    if (notes_ == nullptr || noteCount_ == 0) {
        stop();
        return;
    }
    beginNote(nowMs);
}

void ToneSequence::update(std::uint32_t nowMs)
{
    if (phase_ == Phase::Stopped) {
        return;
    }

    const auto duration =
        phase_ == Phase::Note
            ? notes_[noteIndex_].durationMs
            : gapMs_;
    if (nowMs - phaseStartedMs_ < duration) {
        return;
    }

    if (phase_ == Phase::Note) {
        output_.stop();
        phase_ = Phase::Gap;
        phaseStartedMs_ = nowMs;
        return;
    }

    ++noteIndex_;
    if (noteIndex_ >= noteCount_) {
        stop();
        return;
    }
    beginNote(nowMs);
}

void ToneSequence::stop()
{
    output_.stop();
    phase_ = Phase::Stopped;
}

void ToneSequence::beginNote(std::uint32_t nowMs)
{
    const auto frequency = notes_[noteIndex_].frequencyHz;
    if (frequency == 0) {
        output_.stop();
    } else {
        output_.setFrequency(frequency);
    }
    phase_ = Phase::Note;
    phaseStartedMs_ = nowMs;
}
