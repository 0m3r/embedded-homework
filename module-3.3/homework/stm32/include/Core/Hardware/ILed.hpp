#pragma once

class ILed {
public:
    virtual ~ILed() = default;

    virtual void set(bool on) = 0;
    virtual bool isOn() const = 0;
};
