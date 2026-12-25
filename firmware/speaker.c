#include <lpc214x.h>
#include "speaker.h"
#include "timer.h"

#define SPEAKER (1U << 25)
#define HALF_PERIOD_US 500U

void speaker_init(void)
{
    PINSEL1 &= ~(3U << 18);
    IO0DIR |= SPEAKER;
    IOCLR0 = SPEAKER;
}

static void beep(unsigned int duration_ms)
{
    unsigned int start = timer0_now_us();
    unsigned int offset;
    /* One complete nominal 1 kHz period per millisecond. */
    for (offset = 0U; offset < duration_ms * 1000U; offset += 1000U)
    {
        IOSET0 = SPEAKER;
        timer0_wait_since(start, offset + HALF_PERIOD_US);
        IOCLR0 = SPEAKER;
        timer0_wait_since(start, offset + 1000U);
    }
}

void speaker_play_morse(const char *code)
{
    while (*code != '\0')
    {
        beep((*code == '.') ? MORSE_UNIT_MS : 3U * MORSE_UNIT_MS);
        ++code;
        if (*code != '\0')
            timer0_delay_ms(MORSE_UNIT_MS);
    }
}
