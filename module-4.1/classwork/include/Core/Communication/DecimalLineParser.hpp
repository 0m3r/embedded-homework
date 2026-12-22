#pragma once

#include <cstdint>

enum class DecimalLineEvent : std::uint8_t {
    None,
    ValueReady,
    Invalid
};

struct DecimalLineParserConfig {
    std::uint8_t maximumDigits;
};

class DecimalLineParser {
public:
    explicit DecimalLineParser(
        const DecimalLineParserConfig& config);

    bool init();
    DecimalLineEvent push(
        std::uint8_t byte,
        std::uint16_t& value);

private:
    void reset();

    const DecimalLineParserConfig config_;
    std::uint16_t value_ = 0;
    std::uint8_t digits_ = 0;
    bool overflow_ = false;
};
