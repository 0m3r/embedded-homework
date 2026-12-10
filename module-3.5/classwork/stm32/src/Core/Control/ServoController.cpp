#include "Core/Control/ServoController.hpp"

ServoController::ServoController(
    IAnalogInput& analogInput,
    IServo& servo,
    const ServoControllerConfig& config)
    : analogInput_(analogInput),
      servo_(servo),
      config_(config)
{
}

bool ServoController::init(std::uint32_t now)
{
    if (config_.adcMin >= config_.adcMax ||
        config_.updatePeriodMs == 0) {
        return false;
    }

    if (!readAverage(status_.averageRaw)) {
        return false;
    }

    status_.mode = servo_.mode();
    servo_.setCommand(commandFromAdc(status_.averageRaw));
    status_.command = servo_.command();
    status_.pulseUs = servo_.pulseMicroseconds();
    previousUpdate_ = now;
    return true;
}

bool ServoController::update(std::uint32_t now)
{
    if (now - previousUpdate_ < config_.updatePeriodMs) {
        return false;
    }
    previousUpdate_ += config_.updatePeriodMs;

    std::uint16_t raw = 0;
    if (!readAverage(raw)) {
        return false;
    }

    status_.averageRaw = raw;
    if (!servo_.setCommand(commandFromAdc(raw))) {
        return false;
    }

    status_.command = servo_.command();
    status_.pulseUs = servo_.pulseMicroseconds();
    return true;
}

const ServoControllerStatus& ServoController::status() const
{
    return status_;
}

bool ServoController::readAverage(std::uint16_t& average)
{
    PotentiometerReading reading{};
    for (std::size_t sample = 0; sample < AverageWindow; ++sample) {
        std::uint16_t raw = 0;
        if (!analogInput_.read(raw)) {
            return false;
        }
        reading = potentiometer_.update(raw);
    }

    status_.raw = reading.raw;
    average = reading.averageRaw;
    return true;
}

std::int16_t ServoController::commandFromAdc(std::uint16_t raw) const
{
    if (raw < config_.adcMin) {
        raw = config_.adcMin;
    } else if (raw > config_.adcMax) {
        raw = config_.adcMax;
    }

    const auto adcSpan =
        static_cast<std::uint32_t>(config_.adcMax - config_.adcMin);
    const auto commandMin =
        static_cast<std::int32_t>(servo_.minimumCommand());
    const auto commandSpan =
        static_cast<std::int32_t>(servo_.maximumCommand()) - commandMin;
    return static_cast<std::int16_t>(
        commandMin +
        (static_cast<std::int32_t>(raw - config_.adcMin) *
             commandSpan +
         static_cast<std::int32_t>(adcSpan / 2U)) /
            static_cast<std::int32_t>(adcSpan));
}
