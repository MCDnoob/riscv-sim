#ifndef INSTR_TEST_H
#define INSTR_TEST_H

#include "plat/plat.h"
#include <stdio.h>

#define PATH_PRE "./unit/"

#define assert_int_equal(a, b)                                                                           \
    if (a != b)                                                                                          \
    {                                                                                                    \
        fprintf(stderr, "assert failed: %s(%d) != %s(%d) (%s: %d)\n", #a, a, #b, b, __FILE__, __LINE__); \
        exit(-1);                                                                                        \
    }

static void run_to_ebreak(riscv_t *core)
{
    while (1)
    {
        riscv_word_t pc = core->pc;
        riscv_continue(core, 0);
        if (core->instr.raw == EBREAK)
        {
            break;
        }
    }
}

static void test_riscv_ebreak(riscv_t *core)
{
    riscv_load_bin(core, PATH_PRE "ebreak/obj/image.bin");
    riscv_reset(core);
    run_to_ebreak(core);
    assert_int_equal(core->pc, 0);
}

#define UNIT_TEST(f) {#f, f}

void instr_test(riscv_t *riscv)
{
    static const struct
    {
        const char *name;
        void (*test_func)(riscv_t *riscv);
    } tests[] = {
        UNIT_TEST(test_riscv_ebreak),
    };

    for (int i = 0; i < sizeof(tests) / sizeof(tests[0]); i++)
    {
        printf("Run %s: ", tests[i].name);
        tests[i].test_func(riscv);
        printf("passed\n");
    }
}
#endif