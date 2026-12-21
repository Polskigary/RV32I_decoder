#pragma once
#include <stdint.h>

#define NUM_OF_BYTES 4

typedef enum {
  OP_LOAD = 0x03,   // LB, LH, LW, LBU, LHU
  OP_FENCE = 0x0F,  // FENCE
  OP_IMM = 0x13,    // ADDI, SLTI, SLTIU, XORI, ORI, ANDI, SLLI, SRLI, SRAI
  OP_AUIPC = 0x17,  // AUIPC
  OP_STORE = 0x23,  // SB, SH, SW
  OP_R = 0x33,      // ADD, SUB, SLL, SLT, SLTU, XOR, SRL, SRA, OR, AND
  OP_LUI = 0x37,    // LUI
  OP_BRANCH = 0x63, // BEQ, BNE, BLT, BGE, BLTU, BGEU
  OP_JALR = 0x67,   // JALR
  OP_JAL = 0x6F,    // JAL
  OP_SYSTEM = 0x73, // ECALL, EBREAK
  UNKNOWN = 0x00
} opcode_e; // 6:2 real value, 1:0 is always 11, always looking like => bbbbb11

typedef enum {
  // OP_R & OP_IMM
  F3_ADD_SUB = 0x0, // ADD, SUB, ADDI
  F3_SLL = 0x1,     // SLL, SLLI
  F3_SLT = 0x2,     // SLT, SLTI
  F3_SLTU = 0x3,    // SLTU, SLTIU
  F3_XOR = 0x4,     // XOR, XORI
  F3_SR = 0x5,      // SRL, SRA, SRLI, SRAI
  F3_OR = 0x6,      // OR, ORI
  F3_AND = 0x7,     // AND, ANDI

  // OP_BRANCH
  F3_BEQ = 0x0,
  F3_BNE = 0x1,
  F3_BLT = 0x4,
  F3_BGE = 0x5,
  F3_BLTU = 0x6,
  F3_BGEU = 0x7,

  // OP_LOAD
  F3_LB = 0x0,
  F3_LH = 0x1,
  F3_LW = 0x2,
  F3_LBU = 0x4,
  F3_LHU = 0x5,

  // OP_STORE
  F3_SB = 0x0,
  F3_SH = 0x1,
  F3_SW = 0x2,

  // OP_JALR, OP_FENCE, OP_SYSTEM
  F3_JALR = 0x0,
  F3_FENCE = 0x0,
  F3_SYSTEM = 0x0
} funct3_e; // 3 bits

typedef enum {
  F7_BASE = 0x00, // ADD, SLL, SLT, SLTU, XOR, SRL, OR, AND, SLLI, SRLI
  F7_ALT = 0x20   // SUB, SRA, SRAI
} funct7_e;       // 7 bits

typedef struct {
  opcode_e op;
  union {
    struct {
      funct3_e fn3;
      funct7_e fn7;
      int rd, rs1, rs2;
    } r;
    struct {
      funct3_e fn3;
      funct7_e fn7; // for SLLI, SRLI, SRAI
      int rd, rs1;
      int32_t imm;
    } i;
    struct {
      funct3_e fn3;
      int rs1, rs2;
      int32_t imm;
    } s;
    struct {
      funct3_e fn3;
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
