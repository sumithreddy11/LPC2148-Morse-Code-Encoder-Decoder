#include <lpc214x.h>
#include "clock.h"
#include "timer.h"

void timer0_init(void)
{
    PCONP |= 1U << 1;
    T0TCR = 2U; /* hold counter in reset */
    T0CTCR = 0U;
    T0PR = (unsigned int)(PCLK_HZ / 1000000UL - 1UL);
    T0MCR = 0U; /* free-running counter, no match resets */
    T0IR = 0xFFU;
    T0TCR = 1U;
}

unsigned int timer0_now_us(void)
{
    return T0TC;
}

void timer0_wait_since(unsigned int start, unsigned int us)
{
    /* Unsigned subtraction remains valid across one counter wrap. */
    while ((unsigned int)(timer0_now_us() - start) < us)
    {
    }
}

void timer0_delay_us(unsigned int us)
{
    timer0_wait_since(timer0_now_us(), us);
}

void timer0_delay_ms(unsigned int ms)
{
    while (ms-- != 0U)
        timer0_delay_us(1000U);
}
