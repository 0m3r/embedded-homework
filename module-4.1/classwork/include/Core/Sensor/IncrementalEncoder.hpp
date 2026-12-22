#pragma once

#include <cstdint>

#include "Core/Hardware/IEncoderCounter.hpp"

class IncrementalEncoder {
public:
    IncrementalEncoder(
        IEncoderCounter& counter,
        std::uint16_t countsPerDetent);

    bool init();
    std::int32_t update();
    void discardPendingCounts();

private:
    IEncoderCounter& counter_;
    const std::uint16_t countsPerDetent_;
    std::int32_t pendingCounts_ = 0;
};
