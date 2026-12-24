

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

The peripheral clock configuration must be verified against the actual target clock.

## 4. Timer0 Configuration

Timer0 is used to generate periodic match events. The firmware polls these events and toggles GPIO P0.25 to produce a square wave.

| Register | Configured Value |
|---|---|
| T0CTCR | 0x00 |
| T0PR | 0 |
| T0MR0 | 6000 |
| T0MCR | 3 |
| T0TCR | 1 |

### Tone Frequency Calculation

Assuming a 12 MHz peripheral clock:

Timer Tick = 1 / 12000000

Timer Tick ≈ 83.33 ns

Half Period = 6000 × 83.33 ns

Half Period ≈ 0.5 ms

Full Period ≈ 1 ms

Output Frequency ≈ 1000 Hz

This gives an approximate 1 kHz audible tone.

The actual dot and dash durations depend on the firmware loop, peripheral clock and compiler settings. Hardware timing measurements are required to verify their accuracy.

## 5. LCD Interfacing

The LCD operates in 4-bit mode using GPIO pins P1.16 through P1.21.

Each 8-bit command or character is transmitted as two 4-bit groups:

1. Higher nibble
2. Enable pulse
3. Lower nibble
4. Enable pulse

This reduces the number of GPIO pins required.

## 6. Morse Code Algorithm

### Encoding

1. Receive ASCII characters through UART.
2. Convert lowercase characters to uppercase.
3. Validate the character.
4. Retrieve its Morse representation from a lookup table.
5. Generate the corresponding audible sequence.
6. Transmit a newline-terminated Morse token.

### Decoding

1. Receive Morse symbols through UART0.
2. Store symbols in a character buffer.
3. Detect the token delimiter.
4. Compare the sequence against the lookup table.
5. Display the decoded ASCII character.

## 7. Known Limitations

- Blocking UART communication.
- Software-delay timing depends on compiler optimization.
- Word spaces are not transmitted by the current encoder.
- LCD wrapping is not explicitly handled.
- Firmware timing requires physical hardware verification.

## 8. Future Engineering Improvements

- Interrupt-driven UART communication.
- Circular buffers for asynchronous data reception.
- Non-blocking timer-based state machines.
- Explicit word-spacing support.
- Hardware validation using a logic analyzer.
- Modular peripheral drivers and automated unit testing.
