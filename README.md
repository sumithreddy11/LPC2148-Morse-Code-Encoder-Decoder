# LPC2148-Morse-Code-Encoder-Decoder
Bare-metal Morse code encoder and decoder using LPC2148 (ARM7TDMI-S), featuring register-level Embedded C programming, UART communication, Timer0-based signal generation, GPIO and LCD interfacing.

## Circuit Implementation

The system consists of two LPC2148 microcontrollers interconnected through UART, with dedicated 16x2 LCD modules and Timer0-based audible Morse signal generation.

![Proteus Circuit Diagram](docs/images/circuit.jpg)

## Simulation Results

### Encoder Input

ASCII characters are received through the virtual terminal and processed by the LPC2148 encoder.

![Encoder Input](docs/images/input.jpg)

### Decoder Output

The encoded Morse sequences are transmitted through UART and converted back into ASCII characters by the LPC2148 decoder.

![Decoder Output](docs/images/decoded-output.jpg)

## Validation

The system was simulated using Proteus 8 Professional to demonstrate:

- UART communication between two LPC2148 microcontrollers
- Alphanumeric Morse code conversion
- LCD interfacing
- Timer-based signal generation
- Successful reconstruction of encoded characters

## Technical Documentation

For detailed LPC2148 pin configuration, UART baud-rate calculations,
Timer0 configuration and firmware implementation, refer to the
[Technical Design Documentation](docs/technical-design.md).

