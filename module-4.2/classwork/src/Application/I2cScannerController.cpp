#include "Application/I2cScannerController.hpp"

#include <cstring>

I2cScannerController::I2cScannerController(
    IByteStream& terminal,
    II2cBus& i2c,
    const I2cScannerControllerConfig& config)
    : terminal_(terminal),
      i2c_(i2c),
      config_(config)
{
}

bool I2cScannerController::init(std::uint32_t)
{
    if (config_.firstAddress > config_.lastAddress ||
        config_.scanCommand == nullptr ||
        config_.scanCommand[0] == '\0' ||
        config_.probeTimeoutMs == 0 ||
        !terminal_.init() ||
        !i2c_.init()) {
        return false;
    }

    writeText("Type \"");
    writeText(config_.scanCommand);
    writeText("\" + Enter to scan the I2C bus\r\n");
    return true;
}

void I2cScannerController::update(std::uint32_t nowMs)
{
    terminal_.update();
    processInput();
    updateScan(nowMs);
}

void I2cScannerController::processInput()
{
    std::uint8_t byte = 0;
    while (terminal_.read(byte)) {
        processByte(byte);
    }
}

void I2cScannerController::processByte(std::uint8_t byte)
{
    if (byte == '\r' || byte == '\n') {
        if (commandLength_ != 0) {
            command_[commandLength_] = '\0';
            processCommand();
            commandLength_ = 0;
        }
        return;
    }

    if (commandLength_ < CommandCapacity - 1) {
        command_[commandLength_++] = static_cast<char>(byte);
    }
}

void I2cScannerController::processCommand()
{
    if (std::strcmp(command_, config_.scanCommand) != 0) {
        writeText("Unknown command: ");
        writeText(command_);
        writeText("\r\n");
        return;
    }

    if (scanning_) {
        writeText("I2C scan already running\r\n");
        return;
    }

    startScan();
}

void I2cScannerController::startScan()
{
    address_ = config_.firstAddress;
    foundCount_ = 0;
    scanning_ = true;
    probeActive_ = false;
    writeText("Scanning I2C bus (0x");
    writeAddress(config_.firstAddress);
    writeText("-0x");
    writeAddress(config_.lastAddress);
    writeText(")...\r\n");
}

void I2cScannerController::updateScan(std::uint32_t nowMs)
{
    if (!scanning_) {
        return;
    }

    if (!probeActive_) {
        if (!i2c_.startAddressProbe(address_)) {
            i2c_.reset();
            finishProbe(false);
            return;
        }
        probeStartedMs_ = nowMs;
        probeActive_ = true;
        return;
    }

    const auto status = i2c_.operationStatus();
    if (status == I2cOperationStatus::Succeeded) {
        finishProbe(true);
    } else if (status == I2cOperationStatus::Failed) {
        finishProbe(false);
    } else if (nowMs - probeStartedMs_ >
               config_.probeTimeoutMs) {
        i2c_.reset();
        finishProbe(false);
    }
}

void I2cScannerController::finishProbe(bool acknowledged)
{
    probeActive_ = false;

    if (acknowledged) {
        ++foundCount_;
        writeText("Found device at 0x");
        writeAddress(address_);
        writeText("\r\n");
    }

    if (address_ == config_.lastAddress) {
        finishScan();
    } else {
        ++address_;
    }
}

void I2cScannerController::finishScan()
{
    scanning_ = false;
    if (foundCount_ == 0) {
        writeText(
            "No I2C devices found "
            "(check wiring and pull-ups)\r\n");
    } else {
        writeText("Done, ");
        writeDecimal(foundCount_);
        writeText(" device(s) found\r\n");
    }
}

void I2cScannerController::writeText(const char* text)
{
    terminal_.write(
        reinterpret_cast<const std::uint8_t*>(text),
        std::strlen(text));
}

void I2cScannerController::writeAddress(std::uint8_t address)
{
    static constexpr char Hex[] = "0123456789ABCDEF";
    const std::uint8_t value[] = {
        static_cast<std::uint8_t>(Hex[address >> 4]),
        static_cast<std::uint8_t>(Hex[address & 0x0F])};
    terminal_.write(value, sizeof(value));
}

void I2cScannerController::writeDecimal(std::uint8_t value)
{
    char digits[3] = {};
    std::size_t count = 0;
    do {
        digits[count++] =
            static_cast<char>('0' + value % 10);
        value /= 10;
    } while (value != 0);

    std::uint8_t output[3] = {};
    for (std::size_t index = 0; index < count; ++index) {
        output[index] = static_cast<std::uint8_t>(
            digits[count - index - 1]);
    }
    terminal_.write(output, count);
}
