#ifndef INSTR_H
#define INSTR_H

#include "types.h"
// OPCODE
#define OPCODE_EBREAK 0b1110011

#define EBREAK 0b00000000000100000000000001110011 // breakpoint instr

typedef union _instr_t
{
    struct
    {
        riscv_word_t opcode : 7;
        riscv_word_t other : 25;
    };
    riscv_word_t raw; // 指令值
} instr_t;

#endif