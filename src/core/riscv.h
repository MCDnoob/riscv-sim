#ifndef RISCV_H
#define RISCV_H
#include "types.h"
#include "device/mem.h"
#include "instr.h"

// 用户寄存器个数
#define RISCV_REGS_COUNT 32

typedef struct _riscv_t
{
    mem_t *flash;                        // flash内存
    riscv_word_t regs[RISCV_REGS_COUNT]; // 用户寄存器
    riscv_word_t pc;                     // pc寄存器

    instr_t instr; // 当前运行指令
} riscv_t;

// 读取一个寄存器的值
#define riscv_read_reg(core, reg) (core->regs[reg])
inline void riscv_write_reg(riscv_t *core, int reg, riscv_word_t val)
{
    if (reg != 0) // 规定0号寄存器的值始终为0
        core->regs[reg] = val;
}

riscv_t *riscv_core_create();
// 设置flash内存区域
void riscv_set_flash(riscv_t *core, mem_t *flash);
// 将二进制文件加载到内存
void riscv_load_bin(riscv_t *core, const char *file);
// cpu复位
void riscv_reset(riscv_t *core);
// 读取内存
riscv_word_t riscv_mem_read(riscv_t *core, riscv_word_t addr, uint8_t *val, int width);
// cpu运行,forever=1:不断地运行，0:运行一次
void riscv_continue(riscv_t *core, int forever);

#endif