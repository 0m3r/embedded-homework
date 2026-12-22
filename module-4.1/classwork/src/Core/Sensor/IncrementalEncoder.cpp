#include "Core/Sensor/IncrementalEncoder.hpp"

IncrementalEncoder::IncrementalEncoder(
    IEncoderCounter& counter,
    std::uint16_t countsPerDetent)
    : counter_(counter),
      countsPerDetent_(countsPerDetent)
{
}

bool IncrementalEncoder::init()
{
    pendingCounts_ = 0;
    return countsPerDetent_ != 0 && counter_.init();
}

std::int32_t IncrementalEncoder::update()
{
    pendingCounts_ += counter_.readDelta();
    const auto detents =
        pendingCounts_ / countsPerDetent_;
    pendingCounts_ -= detents * countsPerDetent_;
    return detents;
}

void IncrementalEncoder::discardPendingCounts()
{
    pendingCounts_ = 0;
}
