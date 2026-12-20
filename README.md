# RISC-V Disassembler

A small C program that reads a binary file of 32-bit little-endian RISC-V instructions and writes a text file. Each line holds the instruction word in hex and its assembly mnemonic.

## Supported instructions

Currently only `add` (R-type) is decoded. Anything else is written as `unknown`.

## Building

```bash
make
```

To remove build artifacts:

```bash
make clean
```

## Usage

```bash
./program input.bin output.txt
```

## Output format
00B50533 add x10, x10, x11

003100B3 add x1, x2, x3

007302B3 add x5, x6, x7

403100B3 unknown

00100093 unknown


The hex is shown as a word, as in the RISC-V spec. The file stores it little-endian, so `00B50533` is the bytes `33 05 B5 00`.

## Quick test

```bash
printf '\x33\x05\xb5\x00\xb3\x00\x31\x00\xb3\x02\x73\x00\xb3\x00\x31\x40\x93\x00\x10\x00' > example.bin
make
./program example.bin example.txt
cat example.txt
```
