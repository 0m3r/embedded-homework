#pragma once

#include <cstdint>

#include "Core/Audio/IToneOutput.hpp"

class Buzzer {
public:
    explicit Buzzer(IToneOutput& output);

    bool init();
    void play(std::uint32_t frequencyHz);
    void stop();

private:
    IToneOutput& output_;
};
