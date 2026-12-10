#include "Core/Control/ServoController.hpp"

ServoController::ServoController(
    IAnalogInput& analogInput,
    Potentiometer<8>& potentiometer,
    IServo& servo,
    const ServoControllerConfig& config)
    : analogInput_(analogInput),
      potentiometer_(potentiometer),
      servo_(servo),
      config_(config)
{
}

bool ServoController::init()
{
    if (config_.adcMin >= config_.adcMax ||
        config_.potentiometerTravelDegrees == 0) {
        return false;
    }

    status_.mode = servo_.mode();
    status_.command = servo_.command();
    status_.pulseUs = servo_.pulseMicroseconds();
    return true;
}

bool ServoController::update()
{
    std::uint16_t raw = 0;
    if (!analogInput_.read(raw)) {
        return false;
    }

    status_.raw = raw;
    status_.averageRaw = potentiometer_.updateRaw(raw);
    status_.potentiometerAngleDegrees =
        angleFromAdc(status_.averageRaw);
    servo_.setCommand(commandFromAdc(status_.averageRaw));
    status_.command = servo_.command();
    status_.pulseUs = servo_.pulseMicroseconds();
    return true;
}

const ServoControllerStatus& ServoController::status() const
{
    return status_;
}

std::int16_t ServoController::commandFromAdc(std::uint16_t raw) const
{
    if (servo_.mode() == ServoMode::Positional) {
        auto angle = angleFromAdc(raw);
        if (angle > static_cast<std::uint16_t>(
                        servo_.maximumCommand())) {
            angle = static_cast<std::uint16_t>(
                servo_.maximumCommand());
        }
        return static_cast<std::int16_t>(angle);
    }

    if (raw <= config_.adcMin) {
        return servo_.minimumCommand();
    }
    if (raw >= config_.adcMax) {
        return servo_.maximumCommand();
    }

    const auto adcSpan = static_cast<std::int32_t>(
        config_.adcMax - config_.adcMin);
    const auto commandMin =
        static_cast<std::int32_t>(servo_.minimumCommand());
    const auto commandSpan =
        static_cast<std::int32_t>(servo_.maximumCommand()) - commandMin;

    return static_cast<std::int16_t>(
        commandMin +
        (static_cast<std::int32_t>(raw - config_.adcMin) *
             commandSpan +
         adcSpan / 2) /
            adcSpan);
}

std::uint16_t ServoController::angleFromAdc(std::uint16_t raw) const
{
    if (raw <= config_.adcMin) {
        return 0;
    }
    if (raw >= config_.adcMax) {
        return config_.potentiometerTravelDegrees;
    }

    const auto adcSpan = static_cast<std::uint32_t>(
        config_.adcMax - config_.adcMin);
    return static_cast<std::uint16_t>(
        (static_cast<std::uint32_t>(raw - config_.adcMin) *
             config_.potentiometerTravelDegrees +
         adcSpan / 2U) /
        adcSpan);
}
