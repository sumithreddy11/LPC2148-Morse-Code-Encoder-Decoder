

# LPC2148 Technical Design

## 1. Hardware Architecture

| Parameter | Specification |
|---|---|
| Microcontroller | NXP LPC2148 |
| Processor Core | ARM7TDMI-S |
| Flash Memory | 512 KB |
| Programming Language | Embedded C |
| Communication Protocol | UART |
| Programming Approach | Bare-metal register-level programming |

## 2. Pin Configuration

| Pin | Function | Description |
|---|---|---|
| P0.0 | TXD0 | UART0 transmission |
| P0.1 | RXD0 | UART0 reception |
| P0.8 | TXD1 | Encoder-to-decoder transmission |
| P0.9 | RXD1 | UART1 reception |
| P0.25 | GPIO Output | Morse tone generation |
| P1.16 | LCD RS | Register selection |
| P1.17 | LCD EN | Enable signal |
| P1.18 | LCD D4 | Data bit 4 |
| P1.19 | LCD D5 | Data bit 5 |
| P1.20 | LCD D6 | Data bit 6 |
| P1.21 | LCD D7 | Data bit 7 |

## 3. UART Communication

The encoder transmits Morse sequences through UART1, while the decoder receives them through UART0.

- Baud Rate: nominally 9600 bps
- Data Bits: 8
- Parity: None
- Stop Bits: 1
- Communication Mode: Asynchronous serial communication

### Baud Rate Calculation

Assuming a peripheral clock of 12 MHz and the default fractional divider:

Baud Rate = PCLK / (16 × Divisor)

Divisor = 12000000 / (16 × 9600)

Divisor = 78.125 ≈ 78

Actual Baud Rate = 12000000 / (16 × 78)

Actual Baud Rate ≈ 9615.38 bps

Baud Rate Error ≈ 0.16%

The divisor value is loaded into the UART divisor latch.

`clock.h` computes the nearest integer divisor and the UART explicitly sets the fractional divider to its default unity ratio. The PLL and peripheral divider are configured by the target startup; verify that PCLK matches the macro.

UART0 uses a receive FIFO and VIC channel 6 / vector slot 0. The ARMCC IRQ handler drains received bytes into a single-producer/single-consumer ring with 127 usable entries and acknowledges the VIC. The foreground consumes bytes; UART1 TX remains polled. IRQs must be enabled in startup and the handler compiled in ARM mode.

## 4. Timer0 Configuration

Timer0 is a free-running microsecond timebase shared by the LCD and speaker drivers. Unlike the original match-reset implementation, the counter runs continuously and software waits for elapsed time using unsigned subtraction.

| Register | Configured Value |
|---|---|
| T0CTCR | 0 (timer mode) |
| T0PR | PCLK / 1,000,000 - 1 (11 at 12 MHz) |
| T0MCR | 0 (no match reset) |
| T0TCR | 2 during reset, then 1 to enable |

At a 12 MHz PCLK the counter increments every 12 peripheral clock cycles, i.e. once per microsecond. The speaker schedules 500 µs high and 500 µs low phases, giving a nominal 1 kHz tone. Each dot is 100 ms and each dash 300 ms. Symbol, letter and word gaps target 100, 300 and 700 ms respectively. LCD updates, UART transmission and IRQ latency introduce timing overhead/jitter; measure on hardware before treating these as verified values.

## 5. LCD Interfacing

The LCD operates in 4-bit mode using GPIO pins P1.16 through P1.21.

Each 8-bit command or character is transmitted as two 4-bit groups:

1. Higher nibble
2. Enable pulse
3. Lower nibble
4. Enable pulse

This reduces the number of GPIO pins required. The LCD initialization starts with single-nibble reset strobes before entering 4-bit mode. Its delays use Timer0, and the target startup must leave these pins configured as GPIO. R/W must be grounded.

## 6. Morse Code Algorithm

### Encoding

1. Receive ASCII characters through UART.
2. Convert lowercase characters to uppercase.
3. Validate the character.
4. Retrieve its Morse representation from a lookup table.
5. Generate the corresponding audible sequence.
6. Transmit a newline-terminated Morse token. Spaces are encoded as a dedicated slash token (/).

### Decoding

1. Receive Morse symbols through UART0.
2. Store symbols in a character buffer.
3. Detect the token delimiter.
4. Compare the sequence against the lookup table.
5. Display the decoded ASCII character. Empty delimiters are ignored; malformed tokens produce a question mark. The display wraps at 16 characters and clears after 32.

## 7. Known Limitations

- Foreground operations still block; UART RX buffering is finite and there is no flow control.
- UART receive errors are counted. Overflow resynchronization is best-effort, not end-to-end error recovery.
- Host tests exercise shared portable code and verify host-level linkage against mock registers, not ARM execution.
- Target timing, actual IRQ dispatch and pin multiplexing need validation on LPC2148 or Proteus.

## 8. Future Engineering Improvements

- Non-blocking speaker and foreground state machines.
- Interrupt-driven TX and flow control.
- Build and retain real Keil project files and simulation assets.
- Measure UART waveforms, tone frequency, dot/dash/gap timing and IRQ behavior.
