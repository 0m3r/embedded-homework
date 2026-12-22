#pragma once

class ILedOutput {
public:
    virtual ~ILedOutput() = default;

    virtual bool init() = 0;
    virtual void set(bool on) = 0;
};
