#include <lpc214x.h>
#include "uart.h"
#include "clock.h"
#include "common/ring.h"

#define UART_RX_READY (1U << 0)
#define UART_RX_ERROR 0x1EU
#define UART_TX_EMPTY (1U << 5)
#define UART0_IRQ (1U << 6)

static rx_ring_t rx;
static volatile unsigned int rx_errors;

/* Keil ARMCC IRQ entry/return convention. Compile this file in ARM mode. */
__irq void uart0_irq_handler(void)
{
    unsigned int status;
    unsigned char byte;
    while (1)
    {
        status = U0LSR;
        if ((status & UART_RX_ERROR) != 0U)
            ++rx_errors;
        if ((status & UART_RX_READY) == 0U)
            break;
        byte = (unsigned char)U0RBR;
        if ((status & 0x1CU) == 0U && !rx_ring_push(&rx, byte))
            ++rx_errors;
    }
    VICVectAddr = 0U; /* acknowledge VIC */
}

void uart0_init(void)
{
    PCONP |= 1U << 3;
    VICIntEnClr = UART0_IRQ;
    rx_ring_init(&rx);
    rx_errors = 0U;
    PINSEL0 = (PINSEL0 & ~0x0000000FU) | 0x00000005U;
    U0LCR = 0x03U;
    U0IER = 0U;
    U0LCR = 0x83U;
    U0DLM = (UART_DIVISOR >> 8) & 0xFFU;
    U0DLL = UART_DIVISOR & 0xFFU;
    U0FDR = 0x10U;
    U0LCR = 0x03U;
    U0FCR = 0x07U; /* FIFO enable and reset; one-byte trigger */
    VICIntSelect &= ~UART0_IRQ;
    VICVectAddr0 = (unsigned long)uart0_irq_handler;
    VICVectCntl0 = 0x20U | 6U;
    U0IER = 0x01U; /* receive data and character timeout interrupts */
    VICIntEnable = UART0_IRQ;
}

char uart0_getchar(void)
{
    unsigned char byte;
    while (!rx_ring_pop(&rx, &byte))
    {
    }
    return (char)byte;
}

unsigned int uart0_rx_errors(void)
{
    return rx_errors;
}

void uart1_init(void)
{
    PCONP |= 1U << 4;
    PINSEL0 = (PINSEL0 & ~0x000F0000U) | 0x00050000U;
    U1LCR = 0x03U;
    U1IER = 0U;
    U1LCR = 0x83U;
    U1DLM = (UART_DIVISOR >> 8) & 0xFFU;
    U1DLL = UART_DIVISOR & 0xFFU;
    U1FDR = 0x10U;
    U1LCR = 0x03U;
    U1FCR = 0x07U;
}

void uart1_putchar(char ch)
{
    while ((U1LSR & UART_TX_EMPTY) == 0U)
    {
    }
    U1THR = (unsigned char)ch;
}

void uart1_sendstring(const char *str)
{
    while (*str != '\0')
        uart1_putchar(*str++);
}
