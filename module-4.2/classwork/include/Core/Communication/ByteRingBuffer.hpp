#pragma once

#include <cstddef>
#include <cstdint>

class ByteRingBuffer {
public:
    ByteRingBuffer(
        std::uint8_t* storage,
        std::size_t capacity);

    bool valid() const;
    bool push(std::uint8_t byte);
    bool pop(std::uint8_t& byte);

private:
    std::size_t next(std::size_t index) const;

    std::uint8_t* const storage_;
    const std::size_t capacity_;
    volatile std::size_t head_ = 0;
    volatile std::size_t tail_ = 0;
};
