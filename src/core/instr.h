#ifndef INSTR_H
#define INSTR_H

#include "types.h"

#define EBREAK 0b00000000000100000000000001110011 // breakpoint instr

typedef struct _instr_t
{
    riscv_word_t raw; // 指令值
} instr_t;

#endif