#include "riscv.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

riscv_t *riscv_core_create()
{
    riscv_t *core = (riscv_t *)calloc(1, sizeof(riscv_t));
    return core;
}

void riscv_set_flash(riscv_t *core, mem_t *flash)
{
    core->flash = flash;
}

void riscv_load_bin(riscv_t *core, const char *file_name)
{
    FILE *file = fopen(file_name, "rb"); // rb二进制方式读取文件
    if (file == NULL)
    {
        fprintf(stderr, "open file error %s, %d", __FILE__, __LINE__);
        exit(-1);
    }

    if (feof(file))
    {
        fprintf(stderr, "file %s is empty.\n", file_name);
        exit(-1);
    }

    uint8_t *dest = core->flash->mem;
    size_t size;
    while ((size = fread((void *)dest, 1, 1024, file)) > 0)
    {
        dest += size;
    }

    fclose(file);
}

void riscv_reset(riscv_t *core)
{
    core->pc = 0;
    core->instr.raw = 0;
    memset(core->regs, 0, sizeof(core->regs));
}

riscv_word_t riscv_mem_read(riscv_t *core, riscv_word_t addr, uint8_t *val, int width)
{
    return 0;
}

void riscv_continue(riscv_t *core, int forever)
{
    // 1. 取指——从flash中取指
    do
    {
        riscv_word_t *mem = (riscv_word_t *)core->flash->mem;
        if ((core->pc >= core->flash->dev.end) || (core->pc < core->flash->dev.base))
        {
            return;
        }
        // 因为是32位，所以要除以4，得到字节序号位置
        core->instr.raw = mem[(core->pc - core->flash->dev.base) >> 2];

        // 2. 译码
        // 3. 执行
        switch (core->instr.opcode)
        {
        case OPCODE_EBREAK:
            return;
        default:
            core->pc += sizeof(riscv_word_t);
            break;
        }
    } while (forever);
}