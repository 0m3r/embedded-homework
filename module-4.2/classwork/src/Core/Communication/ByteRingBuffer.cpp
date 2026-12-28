#include "Core/Communication/ByteRingBuffer.hpp"

ByteRingBuffer::ByteRingBuffer(
    std::uint8_t* storage,
    std::size_t capacity)
    : storage_(storage),
      capacity_(capacity)
{
}

bool ByteRingBuffer::valid() const
{
    return storage_ != nullptr && capacity_ >= 2;
}

bool ByteRingBuffer::push(std::uint8_t byte)
{
    const auto nextHead = next(head_);
    if (nextHead == tail_) {
        return false;
    }

    storage_[head_] = byte;
    head_ = nextHead;
    return true;
}

bool ByteRingBuffer::pop(std::uint8_t& byte)
{
    if (head_ == tail_) {
        return false;
    }

    byte = storage_[tail_];
    tail_ = next(tail_);
    return true;
}

std::size_t ByteRingBuffer::next(std::size_t index) const
{
    ++index;
    return index == capacity_ ? 0 : index;
}
