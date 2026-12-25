#ifndef FIRMWARE_CLOCK_H
#define FIRMWARE_CLOCK_H

/* Match this to the configured peripheral clock in the Keil startup file.
 * PCLK is not necessarily the crystal frequency or the CPU clock. */
#ifndef PCLK_HZ
#define PCLK_HZ 12000000UL
#endif
#define UART_BAUD 9600UL
#define UART_DIVISOR ((PCLK_HZ + 8UL * UART_BAUD) / (16UL * UART_BAUD))
#if PCLK_HZ < 1000000UL || PCLK_HZ % 1000000UL != 0
#error Timer0 requires an integer-MHz peripheral clock
#endif
#if UART_DIVISOR < 1 || UART_DIVISOR > 65535
#error Unsupported UART divisor
#endif
#endif
