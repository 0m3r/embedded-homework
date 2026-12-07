#include "Core/Audio/Melody.hpp"

Melody::Melody(
    Buzzer& buzzer,
    const Note* notes,
    std::size_t noteCount,
    std::uint32_t gapMs,
    std::uint32_t repeatDelayMs)
    : buzzer_(buzzer),
      notes_(notes),
      noteCount_(noteCount),
      gapMs_(gapMs),
      repeatDelayMs_(repeatDelayMs)
{
}

void Melody::start(std::uint32_t nowMs)
{
    if (notes_ == nullptr || noteCount_ == 0) {
        stop();
        return;
    }

    noteIndex_ = 0;
    beginNote(nowMs);
}

void Melody::stop()
{
    buzzer_.stop();
    phase_ = Phase::Stopped;
}

void Melody::update(std::uint32_t nowMs)
{
    if (phase_ == Phase::Stopped || !phaseElapsed(nowMs)) {
        return;
    }

    if (phase_ == Phase::Note) {
        buzzer_.stop();
        phase_ = Phase::Gap;
        phaseStartedMs_ = nowMs;
        phaseDurationMs_ = gapMs_;
        return;
    }

    if (phase_ == Phase::Gap) {
        ++noteIndex_;
        if (noteIndex_ < noteCount_) {
            beginNote(nowMs);
            return;
        }

        phase_ = Phase::RepeatDelay;
        phaseStartedMs_ = nowMs;
        phaseDurationMs_ = repeatDelayMs_;
        return;
    }

    noteIndex_ = 0;
    beginNote(nowMs);
}

bool Melody::isPlaying() const
{
    return phase_ != Phase::Stopped;
}

void Melody::beginNote(std::uint32_t nowMs)
{
    const auto& note = notes_[noteIndex_];
    if (note.frequencyHz == 0) {
        buzzer_.stop();
    } else {
        buzzer_.play(note.frequencyHz);
    }

    phase_ = Phase::Note;
    phaseStartedMs_ = nowMs;
    phaseDurationMs_ = note.durationMs;
}

bool Melody::phaseElapsed(std::uint32_t nowMs) const
{
    return nowMs - phaseStartedMs_ >= phaseDurationMs_;
}
