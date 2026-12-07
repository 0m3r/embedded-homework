#pragma once

#include <cstdint>

struct Note {
    std::uint16_t frequencyHz;
    std::uint16_t durationMs;
};
