#include <string.h>
#include "plat/plat.h"
#include "core/riscv.h"

int main(int argc, char **argv)
{
    plat_init();

    riscv_t *core = riscv_create();
    return 0;
}
