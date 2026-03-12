#ifndef INSTR_TEST_H
#define INSTR_TEST_H

#include "plat/plat.h"
#include <stdio.h>
#include "core/riscv.h"

#define PATH_PRE "./unit/"
// 用于比较两个整数的值，#a #b输出各自的源代码文本，a，b输出计算后的整数值,#是字符串化运算符。
#define assert_int_equal(a, b)                                                                           \
    if (a != b)                                                                                          \
    {                                                                                                    \
        fprintf(stderr, "assert failed: %s(%d) != %s(%d) (%s: %d)\n", #a, a, #b, b, __FILE__, __LINE__); \
        exit(-1);                                                                                        \
    }

// ebreak的测试函数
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
    // 载入测试二进制代码到flash
    riscv_load_bin(core, PATH_PRE "ebreak/obj/image.bin");
    riscv_reset(core);
    run_to_ebreak(core);
    assert_int_equal(core->pc, 0);
}
/*
 将测试函数和它的名字放到tests数组中
 f：测试函数标识符，例如test_riscv_ebreak
 #f: 字符串化运算符，test_riscv_ebreak->"test_riscv_ebreak"
 宏展开后生成一个结构体初始化选项
 {"test_riscv_ebreak", test_riscv_ebreak}
*/
#define UNIT_TEST(f) {#f, f}

void instr_test(riscv_t *riscv)
{
    static const struct
    {
        const char *name;
        void (*test_func)(riscv_t *riscv); // 函数指针
    } tests[] = {
        // 结构体初始化，展开就是{"test_riscv_ebreak", test_riscv_ebreak}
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