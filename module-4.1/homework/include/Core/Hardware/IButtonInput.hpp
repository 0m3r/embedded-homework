#pragma once

class IButtonInput {
public:
    virtual ~IButtonInput() = default;

    virtual bool init() = 0;
    virtual bool isPressed() const = 0;
};
