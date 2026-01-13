#include "riscv.h"
#include <stdlib.h>

riscv_t *riscv_core_create()
{
    riscv_t *core = (riscv_t *)calloc(1, sizeof(riscv_t));
    return core;
}

void riscv_set_flash(riscv_t *core, mem_t *flash)
{
    core->flash = flash;
}