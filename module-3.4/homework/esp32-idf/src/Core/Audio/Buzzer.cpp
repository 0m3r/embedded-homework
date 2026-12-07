#include "Core/Audio/Buzzer.hpp"

Buzzer::Buzzer(IToneOutput& output)
    : output_(output)
{
}

bool Buzzer::init()
{
    return output_.init();
}

void Buzzer::play(std::uint32_t frequencyHz)
{
    if (frequencyHz == 0) {
        stop();
        return;
    }
    output_.setFrequency(frequencyHz);
}

void Buzzer::stop()
{
    output_.stop();
}
