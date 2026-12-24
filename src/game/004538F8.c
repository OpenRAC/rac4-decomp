#include "common.h"
#include "asm_func.h"

/* Add up $5 bytes from $4 on, two at a time.
 * Hand-written: it adds with trapping add and addi, which SN GCC never emits, and pairs its loads with nops by
 * hand. rac3's func_L39_00590A38 is the same routine and is assembly there (ASM_FUNC in fast_count_chars.c). */
ASM_FUNC(func_004538F8,
    "    addi $2, $0, 0x0\n"
    "    nop\n"
    ".L004538F8_next_pair:\n"
    "    lbu $6, 0x0($4)\n"
    "    nop\n"
    "    lbu $7, 0x1($4)\n"
    "    addi $4, $4, 0x2\n"
    "    add $2, $2, $6\n"
    "    addi $5, $5, -0x2\n"
    "    bgtz $5, .L004538F8_next_pair\n"
    "    add $2, $2, $7\n"
    "    jr $31\n"
    "    nop\n"
);
