#include "device.h"

void device_init(device_t *dev, const char *name, riscv_word_t attr,
                 riscv_word_t base, riscv_word_t size)
{
    dev->name = name;
    dev->attr = attr;
    dev->base = base;
    dev->end = base + size;
}