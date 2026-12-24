#include <lpc214x.h>
#include "uart.h"

#define UART_DIVISOR 78U
#define UART_RX_READY (1U << 0)
#define UART_TX_EMPTY (1U << 5)

/* UART0 Initialization */
void uart0_init(void)
{
    // Configure P0.0 and P0.1 for UART0
    PINSEL0 = (PINSEL0 & ~0x0000000FU)
              | 0x00000005U;

    // Enable divisor latch access
    U0LCR = 0x83;

    // Set baud-rate divisor
    U0DLM = 0;
    U0DLL = UART_DIVISOR;

    // Configure 8N1 and disable divisor latch access
    U0LCR = 0x03;
}

/* UART0 Receive */
char uart0_getchar(void)
{
    while (!(U0LSR & UART_RX_READY))
    {
        // Wait for incoming data
    }

    return (char)U0RBR;
}

/* UART1 Initialization */
void uart1_init(void)
{
    // Configure P0.8 and P0.9 for UART1
    PINSEL0 = (PINSEL0 & ~0x000F0000U)
              | 0x00050000U;

    U1LCR = 0x83;

    U1DLM = 0;
    U1DLL = UART_DIVISOR;

    U1LCR = 0x03;
}

/* UART1 Transmit Character */
void uart1_putchar(char ch)
{
    while (!(U1LSR & UART_TX_EMPTY))
    {
        // Wait until transmit register is available
    }

    U1THR = (unsigned char)ch;
}

/* UART1 Transmit String */
void uart1_sendstring(const char *str)
{
    while (*str != '\0')
    {
        uart1_putchar(*str);
        str++;
    }
}
