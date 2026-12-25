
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

The system uses two independent LPC2148 microcontrollers. The encoder converts incoming ASCII text to Morse symbols and produces visual and audible feedback. The decoder receives framed Morse tokens over UART, reconstructs ASCII, and displays the result.

```mermaid
flowchart TB
    VT["Virtual terminal<br/>ASCII input"]

    subgraph ENC["LPC2148 #1 · Encoder"]
        direction TB
        ERX["UART0 RX interrupt"]
        ERING["RX ring buffer<br/>127-byte capacity"]
        EAPP["Encoder application<br/>Validate and encode ASCII"]
        ETX["UART1 TX driver"]
        ELCD["4-bit LCD driver"]
        ETONE["Speaker driver"]
        ETIMER["Timer0 timebase<br/>1 µs nominal tick"]

        ERX --> ERING --> EAPP
        EAPP --> ETX
        EAPP --> ELCD
        EAPP --> ETONE
        ETIMER -. timing .-> ELCD
        ETIMER -. timing .-> ETONE
    end

    subgraph DEC["LPC2148 #2 · Decoder"]
        direction TB
        DRX["UART0 RX interrupt"]
        DRING["RX ring buffer<br/>127-byte capacity"]
        DAPP["Morse token parser<br/>Decode to ASCII"]
        DLCD["4-bit LCD driver"]
        DTIMER["Timer0 timebase"]

        DRX --> DRING --> DAPP --> DLCD
        DTIMER -. timing .-> DLCD
    end

    LCD1["Encoder LCD<br/>Character and Morse code"]
    SPK["Speaker<br/>Dot / dash tones"]
    LCD2["Decoder LCD<br/>Decoded ASCII text"]

    VT -->|"UART0 · P0.1 RX"| ERX
    ETX ==>|"UART link · P0.8 TX → P0.1 RX<br/>9600 baud, 8N1"| DRX
    ELCD -->|"GPIO P1.16–P1.21"| LCD1
    ETONE -->|"GPIO P0.25"| SPK
    DLCD -->|"GPIO P1.16–P1.21"| LCD2

    classDef input fill:#f1f5f9,stroke:#64748b,color:#0f172a
    classDef comm fill:#dbeafe,stroke:#2563eb,color:#172554
    classDef logic fill:#e0f2fe,stroke:#0284c7,color:#0c4a6e
    classDef timing fill:#fef3c7,stroke:#d97706,color:#78350f
    classDef output fill:#dcfce7,stroke:#16a34a,color:#14532d
    class VT input
    class ERX,ERING,ETX,DRX,DRING comm
    class EAPP,DAPP logic
    class ELCD,ETONE,ETIMER,DLCD,DTIMER timing
    class LCD1,SPK,LCD2 output
```

**Data path:** solid arrows represent character or Morse-token flow and GPIO output; the thick arrow is the inter-microcontroller serial connection. Dashed arrows show the Timer0 timing dependencies. UART0 reception uses an interrupt and a ring buffer on each MCU; UART1 transmission remains polled.

Both devices share a common ground. The nominal UART baud rate and timer tick assume the configured peripheral clock matches `PCLK_HZ`; the original circuit is shown below, and the refactored firmware still requires target validation.

## Key Features

- Bare-metal Embedded C programming
- Direct peripheral register manipulation
- Dual-microcontroller UART communication
- Timer0-based square-wave generation
- 4-bit LCD interfacing
- Alphanumeric Morse encoding and decoding
- Character validation and lookup-table processing
- Interrupt-driven UART0 reception with a 127-byte usable ring buffer
- Shared hardware-independent Morse codec and protocol parser
- Hardware timer-based delays and nominal 1:3:7 Morse timing
- Host unit tests and mock-register compile/link checks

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

These screenshots are historical evidence from the original academic simulation. The refactored firmware has not yet been rebuilt or rerun in Keil/Proteus.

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

The host tests cover all 36 alphanumeric mappings, lower-case normalization, spaces, malformed tokens and ring-buffer behavior. Run `sh tests/run.sh` to reproduce them.


## Build and Simulation Instructions

### Prerequisites

- Keil uVision with LPC2148 device support
- Compatible ARM compiler and startup files
- Proteus 8 Professional

### Building the Firmware

1. Create two separate Keil projects targeting LPC2148.
2. For both targets, add `firmware/uart.c`, `lcd.c`, `timer.c`, `common/morse.c` and `common/ring.c`.
3. Add `encoder/main.c` and `speaker.c` only to the encoder target; add `decoder/main.c` only to the decoder target.
4. Use the legacy Keil ARMCC compiler with the LPC2148 device header and startup file. Compile the IRQ handler in ARM mode, enable IRQs and use the startup IRQ vector that dispatches through the VIC. VIC slot 0 must be available.
5. Set the peripheral clock to match `PCLK_HZ` in `firmware/clock.h` (default 12 MHz). The clock macro does not configure the PLL or peripheral divider. Configure the LCD pins as GPIO rather than trace functions, with LCD R/W grounded.
6. Enable HEX file generation and build each target separately. Do not include host mock registers in either target.

### Running the Simulation

1. Recreate the circuit using the provided schematic image.
2. Load the encoder HEX file into the first LPC2148.
3. Load the decoder HEX file into the second LPC2148.
4. Connect encoder UART1 TX to decoder UART0 RX.
5. Configure the virtual terminal for 9600 baud, 8N1.
6. Run the simulation and enter alphanumeric text.
7. Observe the LCD output and signal generation.

The original Keil and Proteus project files are not currently included. Clock assumptions, IRQ startup and the actual wiring must be verified when rebuilding. The UART framing is 8N1; each LF-terminated token represents one letter/digit or `/` for a space. Pace input to avoid overflowing the receive buffer.

## Host tests

Run on a system with a C compiler and POSIX shell:

```sh
sh tests/run.sh
```

The script tests Morse round trips, delimiter handling, invalid tokens and ring-buffer full/empty/wraparound behavior, then syntax-checks and links each app against mock register symbols. The GitHub workflow runs the same script. Mock builds are not ARM executables or hardware simulations.

## Technical Documentation

Detailed peripheral configuration, register-level implementation,
UART baud-rate calculations and Timer0 calculations are available in the
[Technical Design Documentation](docs/technical-design.md).

## Known Limitations

- UART0 RX is interrupt-driven, but foreground reads, UART1 TX and tone/LCD operations remain blocking.
- The finite RX ring has 127 usable bytes. Long bursts during playback may overflow; the error counter and decoder resynchronization are best-effort without flow control.
- Encoder input is limited to 63 characters per line; unsupported ASCII characters are rejected. Decoder wraps after 16 characters and clears after 32.
- Tone and Morse gaps are nominal; GPIO overhead, interrupts and LCD/UART processing add timing jitter. Hardware measurements remain necessary.



## Acknowledgements

Developed as a collaborative academic project at Amrita Vishwa Vidyapeetham as part of the Microcontroller and Interfacing Laboratory.

