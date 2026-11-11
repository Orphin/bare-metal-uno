#include "drivers/l289n.h" 

L298NDriver::L298NDriver(GpioPin enable, GpioPin in1, GpioPin in2)
    : m_enable(enable), m_in1(in1), m_in2(in2)
{
  
}

void L298NDriver::init()
{
    // Configure output pins as low before setting them as output to avoid unintended behavior
    gpio_set_low(m_in1.port, m_in1.pin);
    gpio_set_low(m_in2.port, m_in2.pin);
    gpio_set_output(m_in1.port, m_in1.pin);
    gpio_set_output(m_in2.port, m_in2.pin);
}