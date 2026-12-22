#include "Core/Communication/DecimalLineParser.hpp"

DecimalLineParser::DecimalLineParser(
    const DecimalLineParserConfig& config)
    : config_(config)
{
}

bool DecimalLineParser::init()
{
    reset();
    return config_.maximumDigits != 0 &&
           config_.maximumDigits <= 5;
}

DecimalLineEvent DecimalLineParser::push(
    std::uint8_t byte,
    std::uint16_t& value)
{
    if (byte >= '0' && byte <= '9') {
        if (digits_ >= config_.maximumDigits) {
            overflow_ = true;
        } else {
            value_ = static_cast<std::uint16_t>(
                value_ * 10U + (byte - '0'));
            ++digits_;
        }
        return DecimalLineEvent::None;
    }

    if (byte != '\r' && byte != '\n') {
        return DecimalLineEvent::None;
    }

    if (digits_ == 0 && !overflow_) {
        return DecimalLineEvent::None;
    }

    const auto event = overflow_
                           ? DecimalLineEvent::Invalid
                           : DecimalLineEvent::ValueReady;
    value = value_;
    reset();
    return event;
}

void DecimalLineParser::reset()
{
    value_ = 0;
    digits_ = 0;
    overflow_ = false;
}
