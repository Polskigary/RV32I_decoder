#include "../include/R32I_decoder.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int32_t assemble(const int *tab) {
  uint32_t full_binary = 0;

  full_binary |= (uint32_t)(tab[0] & 0xff);
  full_binary |= (uint32_t)(tab[1] & 0xff) << 8;
  full_binary |= (uint32_t)(tab[2] & 0xff) << 16;
  full_binary |= (uint32_t)(tab[3] & 0xff) << 24;

  return full_binary;
}

decoded_instr dc_instr(const int *tab) {
  uint32_t binary = assemble(tab);
  decoded_instr d = {0};

  uint32_t opcode = binary & 0x7f;
  uint32_t f3 = (binary >> 12) & 0x7;
  uint32_t f7 = binary >> 25;

  d.op = UNKNOWN;

  switch (opcode) {
  case OP_R:
    switch (f3) {
    case F3_ADD_SUB: // ADD, SUB
    case F3_SR:      // SRL, SRA
      if (f7 == F7_BASE || f7 == F7_ALT) {
        d.op = OP_R;
        d.r.fn3 = f3;
        d.r.fn7 = f7;
        d.r.rd = (binary >> 7) & 0x1f;
        d.r.rs1 = (binary >> 15) & 0x1f;
        d.r.rs2 = (binary >> 20) & 0x1f;
      }
      break;
    case F3_SLL:  // SLL
    case F3_SLT:  // SLT
    case F3_SLTU: // SLTU
    case F3_XOR:  // XOR
    case F3_OR:   // OR
    case F3_AND:  // AND
      if (f7 == F7_BASE) {
        d.op = OP_R;
        d.r.fn3 = f3;
        d.r.fn7 = f7;
        d.r.rd = (binary >> 7) & 0x1f;
        d.r.rs1 = (binary >> 15) & 0x1f;
        d.r.rs2 = (binary >> 20) & 0x1f;
      }
      break;
    default:
      break;
    }
    break;

  case OP_IMM:
    switch (f3) {
    case F3_ADD_SUB: // ADDI
    case F3_SLT:     // SLTI
    case F3_SLTU:    // SLTIU
    case F3_XOR:     // XORI
    case F3_OR:      // ORI
    case F3_AND:     // ANDI
      d.op = OP_IMM;
      d.i.fn3 = f3;
      d.i.rd = (binary >> 7) & 0x1f;
      d.i.rs1 = (binary >> 15) & 0x1f;
      d.i.imm = (int32_t)binary >> 20; // sign-extended 12-bit immediate
      break;
    case F3_SLL: // SLLI
      if (f7 == F7_BASE) {
        d.op = OP_IMM;
        d.i.fn3 = f3;
        d.i.rd = (binary >> 7) & 0x1f;
        d.i.rs1 = (binary >> 15) & 0x1f;
        d.i.imm = (binary >> 20) & 0x1f; // 5-bit shift amount (shamt)
      }
      break;
    case F3_SR: // SRLI, SRAI
      if (f7 == F7_BASE || f7 == F7_ALT) {
        d.op = OP_IMM;
        d.i.fn3 = f3;
        d.i.rd = (binary >> 7) & 0x1f;
        d.i.rs1 = (binary >> 15) & 0x1f;
        d.i.imm =
            (binary >> 20) & 0x1f; // 5-bit shamt; distinguish SRLI/SRAI via f7
      }
      break;
    default:
      break;
    }
    break;

  case OP_LOAD:
    switch (f3) {
    case F3_LB:  // LB
    case F3_LH:  // LH
    case F3_LW:  // LW
    case F3_LBU: // LBU
    case F3_LHU: // LHU
      d.op = OP_LOAD;
      d.i.fn3 = f3;
      d.i.rd = (binary >> 7) & 0x1f;
      d.i.rs1 = (binary >> 15) & 0x1f;
      d.i.imm = (int32_t)binary >> 20; // sign-extended 12-bit offset
      break;
    default:
      break;
    }
    break;

  case OP_STORE:
    switch (f3) {
    case F3_SB: // SB
    case F3_SH: // SH
    case F3_SW: // SW
    {
      // S-type immediate: imm[11:5] | imm[4:0]
      int32_t imm = (((binary >> 25) & 0x7f) << 5) | ((binary >> 7) & 0x1f);
      if (imm & 0x800)
        imm |= ~0xFFF; // sign-extend 12-bit value
      d.op = OP_STORE;
      d.s.fn3 = f3;
      d.s.rs1 = (binary >> 15) & 0x1f;
      d.s.rs2 = (binary >> 20) & 0x1f;
      d.s.imm = imm;
      break;
    }
    default:
      break;
    }
    break;

  case OP_BRANCH:
    switch (f3) {
    case F3_BEQ:  // BEQ
    case F3_BNE:  // BNE
    case F3_BLT:  // BLT
    case F3_BGE:  // BGE
    case F3_BLTU: // BLTU
    case F3_BGEU: // BGEU
    {
      // B-type immediate: imm[12] | imm[11] | imm[10:5] | imm[4:1] | 0
      int32_t imm =
          (((binary >> 31) & 0x1) << 12) | (((binary >> 7) & 0x1) << 11) |
          (((binary >> 25) & 0x3f) << 5) | (((binary >> 8) & 0xf) << 1);
      if (imm & 0x1000)
        imm |= ~0x1FFF; // sign-extend 13-bit offset
      d.op = OP_BRANCH;
      d.b.fn3 = f3;
      d.b.rs1 = (binary >> 15) & 0x1f;
      d.b.rs2 = (binary >> 20) & 0x1f;
      d.b.imm = imm;
      break;
    }
    default:
      break;
    }
    break;

  case OP_LUI:   // LUI
  case OP_AUIPC: // AUIPC
    d.op = opcode;
    d.u.rd = (binary >> 7) & 0x1f;
    d.u.imm = binary & 0xFFFFF000; // upper 20-bit immediate
    break;

  case OP_JAL: { // JAL
    // J-type immediate: imm[20] | imm[19:12] | imm[11] | imm[10:1] | 0
    int32_t imm =
        (((binary >> 31) & 0x1) << 20) | (((binary >> 12) & 0xff) << 12) |
        (((binary >> 20) & 0x1) << 11) | (((binary >> 21) & 0x3ff) << 1);
    if (imm & 0x100000)
      imm |= ~0x1FFFFF; // sign-extend 21-bit offset
    d.op = OP_JAL;
    d.j.rd = (binary >> 7) & 0x1f;
    d.j.imm = imm;
    break;
  }

  case OP_JALR: // JALR
    if (f3 == F3_JALR) {
      d.op = OP_JALR;
      d.i.fn3 = f3;
      d.i.rd = (binary >> 7) & 0x1f;
      d.i.rs1 = (binary >> 15) & 0x1f;
      d.i.imm = (int32_t)binary >> 20; // sign-extended 12-bit offset
    }
    break;

  case OP_FENCE: // FENCE
    if (f3 == F3_FENCE) {
      d.op = OP_FENCE;
      d.i.fn3 = f3;
      d.i.rd = (binary >> 7) & 0x1f;
      d.i.rs1 = (binary >> 15) & 0x1f;
      d.i.imm = (binary >> 20) & 0xfff; // fm | pred | succ
    }
    break;

  case OP_SYSTEM: // ECALL, EBREAK
    if (f3 == F3_SYSTEM) {
      uint32_t imm12 = (binary >> 20) & 0xfff;
      if (imm12 == 0x000 || imm12 == 0x001) { // 0x000 = ECALL, 0x001 = EBREAK
        d.op = OP_SYSTEM;
        d.i.fn3 = f3;
        d.i.rd = (binary >> 7) & 0x1f;
        d.i.rs1 = (binary >> 15) & 0x1f;
        d.i.imm = imm12;
      }
    }
    break;

  default: // Unknown opcode
    break;
  }

  return d;
}

char *bin_to_hex(const int *tab) {
  const char *digits = "0123456789ABCDEF";
  char *out = malloc(9);
  if (!out)
    return NULL;
  for (int i = 0; i < 4; i++) {
    out[2 * i] = digits[(tab[3 - i] >> 4) & 0xf];
    out[2 * i + 1] = digits[tab[3 - i] & 0xf];
  }
  out[8] = '\0';
  return out;
}

const char *instr_to_str(decoded_instr instr) {
  static char buf[64];

  switch (instr.op) {
  case OP_R:
    if (instr.r.fn3 == F3_ADD_SUB && instr.r.fn7 == F7_BASE) {
      snprintf(buf, sizeof buf, "add x%d, x%d, x%d", instr.r.rd, instr.r.rs1,
               instr.r.rs2);
    } else {
      snprintf(buf, sizeof buf, "unknown R-type");
    }
    break;
  default:
    snprintf(buf, sizeof buf, "unknown");
    break;
  }
  return buf;
}
