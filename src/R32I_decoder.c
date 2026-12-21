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
    case F3_ADD_SUB:
      switch (f7) {
      case F7_BASE:
        d.op = OP_R;
        d.r.fn3 = F3_ADD_SUB;
        d.r.fn7 = F7_BASE;
        d.r.rd = (binary >> 7) & 0x1f;
        d.r.rs1 = (binary >> 15) & 0x1f;
        d.r.rs2 = (binary >> 20) & 0x1f;
        break;
      default:
        break;
      }
      break;
    default:
      break;
    }
    break;
  default:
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
