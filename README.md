# Binary and Hex Explorer

An interactive C command-line tool for exploring how 32-bit integers are represented and manipulated at the bit and byte level.

## Features

- **Multi-Base Representation**: Displays any 32-bit integer in unsigned decimal, signed decimal (two's complement), zero-padded hexadecimal (`0x%08X`), and 4-bit grouped binary.
- **Indexed Bit Table**: Shows bit positions `31` down to `0` aligned above each bit's current value (`0` or `1`) in two readable 16-bit rows.
- **Interactive Bit Manipulation**: Set (`|`), clear (`& ~`), or toggle (`^`) any bit index (`0..31`), with a live preview of the active bitmask in hex and binary.
- **Safe Input Validation**: Uses `fgets`, `strtoul`/`strtol`, `errno`/`ERANGE`, and whitespace/length checks to reject invalid input, trailing garbage, negative unsigned values, and out-of-range bit indices.
- **Memory & Endianness Inspection *(Stretch Goal)***: Prints raw byte offsets and pointer addresses using `const unsigned char *`, detects Little-Endian vs. Big-Endian byte order at runtime, and explains why architectures differ.

## Build & Run

Compile with strict warnings enabled:

```bash
gcc -Wall -Wextra -Werror hexview.c -o hexview
```

On Windows:

```powershell
gcc -Wall -Wextra -Werror hexview.c -o hexview.exe
.\hexview.exe
```

## Sample Session

```text
=== Binary and Hex Explorer ===
Enter an unsigned 32-bit integer (0..4294967295): 16909060

=== Value Summary ===
Unsigned decimal : 16909060
Signed decimal   : 16909060
Hexadecimal      : 0x01020304
Binary           : 0000 0001 0000 0010 0000 0011 0000 0100

Bit Table:
Bit: 31 30 29 28  27 26 25 24  23 22 21 20  19 18 17 16
Val : 0  0  0  0   0  0  0  1   0  0  0  0   0  0  1  0

Bit: 15 14 13 12  11 10  9  8   7  6  5  4   3  2  1  0
Val : 0  0  0  0   0  0  1  1   0  0  0  0   0  1  0  0
=====================

Choice (0..6): 5

Memory Bytes (in address order):
  Offset +0 : 0x04
  Offset +1 : 0x03
  Offset +2 : 0x02
  Offset +3 : 0x01

Choice (0..6): 3
Enter bit index (0..31) : 31

Operation        : TOGGLE (XOR)
Mask (hex)       : 0x80000000
Binary           : 1000 0000 0000 0000 0000 0000 0000 0000

=== Value Summary ===
Unsigned decimal : 2164392705
Signed decimal   : -2130574591
Hexadecimal      : 0x81020301
Binary           : 1000 0001 0000 0010 0000 0011 0000 0001
```

## Bitwise Reference

| Operation | Expression | Why It Works |
| :--- | :--- | :--- |
| **Read bit** | `(value >> pos) & 1U` | Shifts target bit to position `0`, masks out all higher bits. |
| **Set bit** | `value \| (1U << pos)` | `x \| 1 = 1` turns bit `pos` on; `x \| 0 = x` leaves others unchanged. |
| **Clear bit** | `value & ~(1U << pos)` | `x & 0 = 0` turns bit `pos` off; `x & 1 = x` leaves others unchanged. |
| **Toggle bit** | `value ^ (1U << pos)` | `x ^ 1` flips bit `pos`; `x ^ 0 = x` leaves others unchanged. |

## Key Low-Level Takeaways

- **Why `1U << pos` instead of `1 << pos`?** Left-shifting signed `1` into bit `31` overflows a signed 32-bit `int` and is undefined behavior in C. Using unsigned `1U` makes `1U << 31` (`0x80000000`) well-defined.
- **Two's Complement**: The same 32 bits (`0x81020301`) represent `2164392705` as `uint32_t` and `-2130574591` as `int32_t`.
- **Byte Order (Endianness)**: On Little-Endian CPUs (x86/x64, most ARM), `0x01020304` is stored least-significant byte first (`04 03 02 01`). On Big-Endian systems (and network protocols), it is stored most-significant byte first (`01 02 03 04`).
- **Safe Raw Byte Inspection**: Reading a variable through `const unsigned char *` is explicitly allowed by C's aliasing rules and avoids sign-extension bugs when printing bytes `>= 0x80`.

## Project Structure

- [hexview.c](hexview.c) — Complete implementation (input validation, display helpers, bitwise operations, interactive CLI, memory & endianness inspection)
- [README.md](README.md) — Documentation, build guide, and reference notes
- [.gitignore](.gitignore) — Excludes compiled binaries and object files
