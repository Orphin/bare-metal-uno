#include "drivers/l289n.h" 

L298NDriver::L298NDriver(PwmChannel enable, GpioPin in1, GpioPin in2)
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
    pwm_disable(m_enable); // Disable PWM output initially
}

void L298NDriver::set_power(int16_t power)
{
    // Clamp power to range -255 to 255
    power = (power < -L298N_MAX_POWER) ? -L298N_MAX_POWER : (power > L298N_MAX_POWER) ? L298N_MAX_POWER : power;
    
    if (power == 0)
    {
        coast();
        return;
    }
    pwm_disable(m_enable);
    if (power > 0)
    {
        gpio_set_high(m_in1.port, m_in1.pin);
        gpio_set_low(m_in2.port, m_in2.pin);
    }
    else
    {
        gpio_set_low(m_in1.port, m_in1.pin);
        gpio_set_high(m_in2.port, m_in2.pin);
        power = -power; // Make power positive for PWM duty cycle
    }
    pwm_set_duty_cycle(m_enable, static_cast<uint8_t>(power));
    pwm_enable(m_enable);
}

void L298NDriver::coast()
{
    pwm_disable(m_enable);
    gpio_set_low(m_in1.port, m_in1.pin);
    gpio_set_low(m_in2.port, m_in2.pin);
}

void L298NDriver::brake()
{
    pwm_disable(m_enable);
    gpio_set_high(m_in1.port, m_in1.pin);
    gpio_set_high(m_in2.port, m_in2.pin);
    // 0xFF corresponds to 100% duty cycle (255/255)
    pwm_set_duty_cycle(m_enable, L298N_MAX_POWER);
    pwm_enable(m_enable);
}