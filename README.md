# RV32I Disassembler

A small C program that reads a binary file of 32-bit little-endian RISC-V instructions and writes a text file. Each line holds the instruction word in hex and its assembly mnemonic.

## Supported instructions

Full RV32I base integer instruction set (40 instructions):

- **R-type:** `add`, `sub`, `sll`, `slt`, `sltu`, `xor`, `srl`, `sra`, `or`, `and`
- **I-type:** `addi`, `slti`, `sltiu`, `xori`, `ori`, `andi`, `slli`, `srli`, `srai`, `lb`, `lh`, `lw`, `lbu`, `lhu`, `jalr`, `fence`, `ecall`, `ebreak`
- **S-type:** `sb`, `sh`, `sw`
- **B-type:** `beq`, `bne`, `blt`, `bge`, `bltu`, `bgeu`
- **U-type:** `lui`, `auipc`
- **J-type:** `jal`

Any unrecognized instruction is written as `unknown`.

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

```text
00B50533 add x10, x10, x11

003100B3 add x1, x2, x3

007302B3 add x5, x6, x7

403100B3 sub x1, x2, x3

00100093 addi x1, x0, 1
```

The hex is shown as a 32-bit word, as in the RISC-V spec. The file stores it little-endian, so `00B50533` corresponds to the bytes `33 05 B5 00`.

## Quick test

```bash
printf '\x33\x05\xb5\x00\xb3\x00\x31\x00\xb3\x02\x73\x00\xb3\x00\x31\x40\x93\x00\x10\x00' > example.bin
make
./program example.bin example.txt
cat example.txt
```
```
