#ifndef UART_H
#define UART_H

void uart0_init(void);
char uart0_getchar(void);

void uart1_init(void);
void uart1_putchar(char ch);
void uart1_sendstring(const char *str);

#endif
