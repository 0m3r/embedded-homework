#include "Core/Sensor/IncrementalEncoder.hpp"

IncrementalEncoder::IncrementalEncoder(
    IEncoderCounter& counter,
    const IncrementalEncoderConfig& config)
    : counter_(counter),
      config_(config),
      positionCounts_(config.initialCount)
{
}

bool IncrementalEncoder::init()
{
    if (config_.countsPerDetent == 0 ||
        config_.minimumCount > config_.maximumCount ||
        config_.initialCount < config_.minimumCount ||
        config_.initialCount > config_.maximumCount) {
        return false;
    }
    return counter_.init();
}

bool IncrementalEncoder::update()
{
    delta_ = counter_.readDelta();
    if (delta_ == 0) {
        return false;
    }

    auto next = positionCounts_ + delta_;
    if (next < config_.minimumCount) {
        next = config_.minimumCount;
    }
    if (next > config_.maximumCount) {
        next = config_.maximumCount;
    }

    const auto changed = next != positionCounts_;
    positionCounts_ = next;
    return changed;
}

std::int32_t IncrementalEncoder::positionCounts() const
{
    return positionCounts_;
}

std::int32_t IncrementalEncoder::positionDetents() const
{
    return positionCounts_ / config_.countsPerDetent;
}

std::int32_t IncrementalEncoder::delta() const
{
    return delta_;
}
