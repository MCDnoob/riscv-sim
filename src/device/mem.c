#include "mem.h"
#include <stdlib.h>
#include <assert.h>

mem_t *mem_create(const char *name, riscv_word_t attr, riscv_word_t base,
                  riscv_word_t size)
{
    mem_t *memory = (mem_t *)calloc(1, sizeof(mem_t));
    assert(memory != NULL);
    device_init(&(memory->dev), name, attr, base, size);
    memory->mem = malloc(size);
    assert(memory->mem != NULL);
    return memory;
}