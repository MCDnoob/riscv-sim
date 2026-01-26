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
    FILE *file = fopen(file_name, "rb");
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