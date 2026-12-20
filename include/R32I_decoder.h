#pragma once
#include <stdint.h>

#define NUM_OF_BYTES 4

typedef enum {
  OP_R = 0x33,
  UNKNOWN = 0x00
} opcode_e; // 6:2 real value, 1:0 is always 11, always looking like => bbbbb11,
            // 7 bits

typedef enum { F3_ADD_SUB = 0x0 } funct3_e; // 3 bits

typedef enum { F7_ADD = 0x00 } funct7_e; // 7 bits

typedef struct {
  opcode_e op;
  union {
    struct {
      funct3_e fn3;
      funct7_e fn7;
      int rd, rs1, rs2;
    } r;
    struct {
      uint8_t fn3;
      int rd, rs1;
      int32_t imm;
    } i;
    struct {
      uint8_t fn3;
      int rs1, rs2;
      int32_t imm;
    } s;
    struct {
      uint8_t fn3;
      int rs1, rs2;
      int32_t imm;
    } b;
    struct {
      int rd;
      int32_t imm;
    } u;
    struct {
      int rd;
      int32_t imm;
    } j;
  };
} decoded_instr;

decoded_instr dc_instr(const int *tab);

char *bin_to_hex(const int *tab);

const char *instr_to_str(decoded_instr instr);
