
# LPC2148 Morse Code Encoder & Decoder

![Embedded C](https://img.shields.io/badge/Language-Embedded_C-blue)
![LPC2148](https://img.shields.io/badge/MCU-LPC2148-orange)
![ARM7](https://img.shields.io/badge/Architecture-ARM7TDMI--S-red)
![UART](https://img.shields.io/badge/Protocol-UART-green)
![Proteus](https://img.shields.io/badge/Validation-Proteus-purple)

## Overview

A bare-metal embedded communication system implemented using two LPC2148 microcontrollers. The system converts ASCII characters into Morse code, generates audible signals using Timer0 and GPIO, and transmits encoded data over UART to a second microcontroller for decoding.

The firmware operates through direct peripheral register manipulation without an operating system.

## System Architecture

```mermaid
flowchart TD
    A[Virtual Terminal] -->|UART0 RX| B[LPC2148 Encoder]
    B --> C[Morse Lookup Table]
    C --> D[16x2 Encoder LCD]
    C --> E[Timer0 Match Events]
    E --> F[GPIO Speaker Output]
    C -->|UART1 TX| G[LPC2148 Decoder UART0 RX]
    G --> H[Morse Decoding]
    H --> I[16x2 Decoder LCD]
```

## Key Features

- Bare-metal Embedded C programming
- Direct peripheral register manipulation
- Dual-microcontroller UART communication
- Timer0-based square-wave generation
- 4-bit LCD interfacing
- Alphanumeric Morse encoding and decoding
- Character validation and lookup-table processing
- Proteus simulation-based validation

## Hardware and Development Environment

| Component | Specification |
|---|---|
| Microcontroller | NXP LPC2148 |
| Processor | ARM7TDMI-S |
| Flash Memory | 512 KB |
| Display | 16x2 Character LCD |
| Communication | UART, nominally 9600 baud |
| Timer | Timer0 |
| Programming Language | Embedded C |
| IDE | Keil uVision4 |
| Simulation | Proteus 8 Professional |

## Circuit Implementation

![Proteus Circuit](docs/images/circuit.jpg)

## Firmware Workflow

### Encoder

1. Receive ASCII input through UART0.
2. Validate and normalize characters.
3. Retrieve the corresponding Morse code.
4. Display the character and Morse representation.
5. Generate audible dots and dashes.
6. Transmit Morse tokens through UART1.

### Decoder

1. Receive Morse symbols through UART0.
2. Store incoming symbols in a character buffer.
3. Identify the token delimiter.
4. Search the Morse lookup table.
5. Display the decoded character on the LCD.

## Simulation Results

### Encoder Input

![Encoder Input](docs/images/input.jpg)

### Decoder Output

![Decoder Output](docs/images/decoded-output.jpg)

## Example Test Cases

| Input | Morse Representation | Expected Decoding |
|---|---|---|
| SOS | ... --- ... | SOS |
| ABC | .- -... -.-. | ABC |
| ARM7 | .- .-. -- --... | ARM7 |
| HELLO | .... . .-.. .-.. --- | HELLO |

These are example test cases. They are not an automated test report.

## Repository Structure

```text
LPC2148-Morse-Code-Encoder-Decoder/
├── firmware/
│   ├── encoder/
│   │   └── main.c
│   └── decoder/
│       └── main.c
├── docs/
│   ├── images/
│   │   ├── circuit.jpg
│   │   ├── input.jpg
│   │   └── decoded-output.jpg
│   └── technical-design.md
└── README.md
```

## Build and Simulation Instructions

### Prerequisites

- Keil uVision with LPC2148 device support
- Compatible ARM compiler and startup files
- Proteus 8 Professional

### Building the Firmware

1. Create two separate Keil projects targeting LPC2148.
2. Add the encoder source to the first project.
3. Add the decoder source to the second project.
4. Configure the required startup files and peripheral clocks.
5. Enable HEX file generation.
6. Build both projects independently.

### Running the Simulation

1. Recreate the circuit using the provided schematic image.
2. Load the encoder HEX file into the first LPC2148.
3. Load the decoder HEX file into the second LPC2148.
4. Connect encoder UART1 TX to decoder UART0 RX.
5. Configure the virtual terminal for 9600 baud, 8N1.
6. Run the simulation and enter alphanumeric text.
7. Observe the LCD output and signal generation.

The original Keil and Proteus project files are not currently included. Clock assumptions must be verified when rebuilding.

## Technical Documentation

Detailed peripheral configuration, register-level implementation,
UART baud-rate calculations and Timer0 calculations are available in the
[Technical Design Documentation](docs/technical-design.md).

## Known Limitations

- Blocking UART communication.
- Software delays depend on compiler optimization.
- Word spaces are not transmitted to the decoder.
- Dot and dash durations require timing calibration.
- Physical hardware validation is pending.

## Development Roadmap

- [ ] Modular UART, GPIO, LCD and Timer drivers
- [ ] Accurate hardware timer-based delays
- [ ] Interrupt-driven UART communication
- [ ] Circular buffer implementation
- [ ] Improved Morse word-spacing support
- [ ] Automated unit testing
- [ ] Reproducible build configuration

## Acknowledgements

Developed as a collaborative academic project at Amrita Vishwa Vidyapeetham as part of the Microcontroller and Interfacing Laboratory.
