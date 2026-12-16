#pragma once

#include <cstdint>

#include "Application/EncoderServoController.hpp"
#include "Core/Hardware/Sg90.hpp"
#include "Core/Sensor/IncrementalEncoder.hpp"
#include "EspIdf/Config.hpp"
#include "EspIdf/Hardware/LedcPwm.hpp"
#include "EspIdf/Hardware/Logger.hpp"
#include "EspIdf/Hardware/PcntEncoder.hpp"
#include "esp_err.h"

class Application {
public:
    esp_err_t init();
    void update();

private:
    void logHeader();
    void logStatus();

    PcntEncoder encoderCounter_{Config::EncoderCounter};
    IncrementalEncoder encoder_{encoderCounter_, Config::Encoder};
    LedcPwm servoPwm_{Config::ServoPwm};
    Sg90 servo_{servoPwm_, Config::Servo};
    EncoderServoController controller_{
        encoder_,
        servo_,
        Config::EncoderServoController};
    Logger logger_{};
    std::uint32_t loggedRows_ = 0;
};
