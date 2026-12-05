#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

template <std::size_t WindowSize>
class MovingAverage {
    static_assert(WindowSize > 0, "Moving average window must not be empty");

public:
    std::uint16_t update(std::uint16_t sample)
    {
        if (!initialized_) {
            samples_.fill(sample);
            sum_ = static_cast<std::uint32_t>(sample) * WindowSize;
            initialized_ = true;
            return sample;
        }

        sum_ -= samples_[index_];
        samples_[index_] = sample;
        sum_ += sample;
        index_ = (index_ + 1U) % WindowSize;
        return static_cast<std::uint16_t>(sum_ / WindowSize);
    }

private:
    std::array<std::uint16_t, WindowSize> samples_{};
    std::uint32_t sum_ = 0;
    std::size_t index_ = 0;
    bool initialized_ = false;
};
