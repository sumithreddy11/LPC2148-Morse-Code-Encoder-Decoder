#ifndef UART_H
#define UART_H

void uart0_init(void);
char uart0_getchar(void); /* blocks in foreground, RX itself is interrupt-driven */
unsigned int uart0_rx_errors(void); /* cumulative dropped bytes / receive errors */
void uart1_init(void);
void uart1_putchar(char ch);
void uart1_sendstring(const char *str);

#endif
