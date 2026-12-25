#ifndef TIMER_H
#define TIMER_H

void timer0_init(void);
unsigned int timer0_now_us(void);
void timer0_wait_since(unsigned int start, unsigned int us);
void timer0_delay_us(unsigned int us);
void timer0_delay_ms(unsigned int ms);

#endif
