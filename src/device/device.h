#ifndef RISCV_DEVICE_H
#define RISCV_DEVICE_H

#include "core/types.h"

typedef struct _device_t
{
    const char *name;  // 外设名称
    riscv_word_t attr; // 设备权限，可读-可写...
    riscv_word_t base; // 基地址
    riscv_word_t end;  // 终止地址
} device_t;

void device_init(device_t *dev, const char *name, riscv_word_t attr,
                 riscv_word_t base, riscv_word_t size);

#endif