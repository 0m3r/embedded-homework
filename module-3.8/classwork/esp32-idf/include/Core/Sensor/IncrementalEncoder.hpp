#pragma once

#include <cstdint>

#include "Core/Hardware/IEncoderCounter.hpp"
#include "Core/Sensor/IEncoder.hpp"

struct IncrementalEncoderConfig {
    std::uint16_t countsPerDetent;
    std::int32_t minimumCount;
    std::int32_t maximumCount;
    std::int32_t initialCount;
};

class IncrementalEncoder final : public IEncoder {
public:
    IncrementalEncoder(
        IEncoderCounter& counter,
        const IncrementalEncoderConfig& config);

    bool init() override;
    bool update() override;
    std::int32_t positionCounts() const override;
    std::int32_t positionDetents() const override;
    std::int32_t delta() const override;

private:
    IEncoderCounter& counter_;
    IncrementalEncoderConfig config_;
    std::int32_t positionCounts_ = 0;
    std::int32_t delta_ = 0;
};
