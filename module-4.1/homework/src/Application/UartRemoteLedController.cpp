#include "Application/UartRemoteLedController.hpp"

UartRemoteLedController::UartRemoteLedController(
    DebouncedButton& button,
    ILedOutput& leds,
    IByteStream& uart,
    ILogger& logger,
    const UartRemoteLedControllerConfig& config)
    : button_(button),
      leds_(leds),
      uart_(uart),
      logger_(logger),
      config_(config)
{
}

bool UartRemoteLedController::init(std::uint32_t nowMs)
{
    if (!leds_.init() ||
        !button_.init(nowMs) ||
        !uart_.init()) {
        return false;
    }

    ledOn_ = false;
    leds_.set(false);
    commandPending_ = false;
    return true;
}

void UartRemoteLedController::update(std::uint32_t nowMs)
{
    uart_.update();
    button_.update(nowMs);

    if (button_.takePress()) {
        commandPending_ = true;
        logger_.log("button pressed\r\n");
    }
    if (commandPending_ &&
        uart_.write(&config_.toggleCommand, 1)) {
        commandPending_ = false;
        logger_.log("uart tx: T\r\n");
    }

    std::uint8_t command = 0;
    while (uart_.read(command)) {
        if (command == config_.toggleCommand) {
            ledOn_ = !ledOn_;
            leds_.set(ledOn_);
            logger_.log(ledOn_
                ? "uart rx: T; leds on\r\n"
                : "uart rx: T; leds off\r\n");
        }
    }
}
