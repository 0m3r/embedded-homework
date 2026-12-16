#include "Application/EncoderServoController.hpp"

EncoderServoController::EncoderServoController(
    IEncoder& encoder,
    IServo& servo,
    const EncoderServoControllerConfig& config)
    : encoder_(encoder),
      servo_(servo),
      config_(config)
{
}

bool EncoderServoController::init()
{
    if (config_.degreesPerDetent == 0 ||
        servo_.mode() != ServoMode::Positional ||
        !encoder_.init()) {
        return false;
    }

    servo_.setCommand(
        angleFromDetents(encoder_.positionDetents()));
    updateStatus();
    return true;
}

bool EncoderServoController::update()
{
    if (!encoder_.update()) {
        return false;
    }

    const auto previousAngle = servo_.command();
    servo_.setCommand(
        angleFromDetents(encoder_.positionDetents()));
    updateStatus();
    return servo_.command() != previousAngle;
}

const EncoderServoControllerStatus&
EncoderServoController::status() const
{
    return status_;
}

std::int16_t EncoderServoController::angleFromDetents(
    std::int32_t detents) const
{
    auto angle = detents * config_.degreesPerDetent;
    if (angle < servo_.minimumCommand()) {
        angle = servo_.minimumCommand();
    }
    if (angle > servo_.maximumCommand()) {
        angle = servo_.maximumCommand();
    }
    return static_cast<std::int16_t>(angle);
}

void EncoderServoController::updateStatus()
{
    status_.positionCounts = encoder_.positionCounts();
    status_.positionDetents = encoder_.positionDetents();
    status_.delta = encoder_.delta();
    status_.angleDegrees = servo_.command();
    status_.pulseUs = servo_.pulseMicroseconds();
}
