#ifndef RISCV_H
#define RISCV_H
#include "types.h"
#include "device/mem.h"

#define RISCV_REGS_COUNT 32

typedef struct _riscv_t
{
    mem_t *flash;
    riscv_word_t regs[RISCV_REGS_COUNT];
    riscv_word_t pc;
} riscv_t;

#define riscv_read_reg(core, reg) (core->regs[reg])
inline void riscv_write_reg(riscv_t *core, int reg, riscv_word_t val)
{
    if (reg != 0)
        core->regs[reg] = val;
}

riscv_t *riscv_core_create();
void riscv_set_flash(riscv_t *core, mem_t *flash);

#endif