#include <string.h>
#include "plat/plat.h"
#include "core/riscv.h"
#include "device/mem.h"
#include "test/instr_test.h"

#define RISCV_FLASH_BASE 0
// flash大小设置为16mb
#define RISCV_FLASH_SIZE (16 * 1024 * 1024)

int main(int argc, char **argv)
{
    plat_init();

    riscv_t *core = riscv_core_create();
    mem_t *flash = mem_create("flash", RISCV_MEM_ATTR_READABLE, RISCV_FLASH_BASE, RISCV_FLASH_SIZE);
    riscv_set_flash(core, flash);

    // riscv_load_bin(core, "./unit/ebreak/obj/image.bin");
    instr_test(core);
    return 0;
}
