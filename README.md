# Binary and Hex Explorer

An interactive C command-line tool for exploring how integers are represented and manipulated at the bit and byte level.

## Core Features

- **Multi-Base Representation**: Accept an integer and display its unsigned decimal, signed decimal (two's complement), hexadecimal, and binary forms.
- **Individual Bit Inspection**: Display each bit's position (`31` down to `0`) alongside its current value (`0` or `1`).
- **Interactive Bit Manipulation**: Set, clear, or toggle any chosen bit and observe the resulting bitmask and updated representations in real time.

## Stretch Goal

- **Memory & Endianness Inspection**: Inspect the raw bytes of an integer in memory and explain why byte order (Little-Endian vs. Big-Endian) differs across CPU architectures.

## What You Learn

- Binary and hexadecimal number systems
- Bitwise operators: `AND` (`&`), `OR` (`|`), `XOR` (`^`), and `NOT` (`~`)
- Bit shifts (`<<`, `>>`) and bitmask construction
- Fixed-width integer representation (`uint32_t` vs. `int32_t`)
- Memory byte layout and endianness

## Build

*(Build and usage instructions will be expanded as the implementation progresses.)*
