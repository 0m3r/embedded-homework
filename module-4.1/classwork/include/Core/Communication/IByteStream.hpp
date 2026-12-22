#pragma once

#include <cstddef>
#include <cstdint>

class IByteStream {
public:
    virtual ~IByteStream() = default;

    virtual bool init() = 0;
    virtual bool read(std::uint8_t& byte) = 0;
    virtual bool write(
        const std::uint8_t* data,
        std::size_t size) = 0;
    virtual void update() = 0;
};
