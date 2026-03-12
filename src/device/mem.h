#ifndef RISCV_MEMORY_H
#define RISCV_MEMORY_H

#include "device.h"

#define RISCV_MEM_ATTR_READABLE (1 << 0)
#define RISCV_MEM_ATTR_WRITEABLE (1 << 1)

typedef struct _mem_t
{
    device_t dev;
    uint8_t *mem; // 具体的内存存储指针
} mem_t;

mem_t *mem_create(const char *name, riscv_word_t attr, riscv_word_t base,
                  riscv_word_t size);

#endif