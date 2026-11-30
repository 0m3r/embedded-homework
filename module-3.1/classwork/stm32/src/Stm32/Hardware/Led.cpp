#include "Hardware/Led.hpp"

Led::Led(
    GPIO_TypeDef* port,
    std::uint16_t pin,
    bool activeHigh)
    : port_(port),
      pin_(pin),
      activeHigh_(activeHigh)
{
}

void Led::off()
{
    set(false);
}

void Led::on()
{
    set(true);
}

bool Led::isOn() const
{
    return on_;
}

void Led::set(bool on)
{
    on_ = on;
    const bool high = on == activeHigh_;
    HAL_GPIO_WritePin(port_, pin_, high ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
