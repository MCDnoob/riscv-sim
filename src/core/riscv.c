#include "riscv.h"
#include <stdlib.h>

riscv_t *core_create()
{
    riscv_t *core = (riscv_t *)calloc(1, sizeof(riscv_t));
    return core;
}