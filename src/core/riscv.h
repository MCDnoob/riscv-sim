#ifndef RISCV_H
#define RISCV_H
#include "types.h"

#define RISCV_REGS_COUNT 32

typedef struct _riscv_t
{
    riscv_word_t regs[RISCV_REGS_COUNT];
    riscv_word_t pc;
} riscv_t;

#define riscv_read_reg(core, reg) (core->regs[reg])
inline void riscv_write_reg(riscv_t *core, int reg, riscv_word_t val)
{
    if (reg != 0)
        core->regs[reg] = val;
}

riscv_t *core_create();

#endif