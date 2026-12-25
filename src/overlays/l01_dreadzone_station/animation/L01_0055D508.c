#include "common.h"
#include "asm_func.h"

/* 1 if the $6 bytes at $4 and at $5 are the same, compared by doublewords, else 0.
 * Hand-written: it counts with trapping addi, which SN GCC never emits, and $1 holds a value. rac3's
 * func_L03_003FB6C8 is the same routine and is assembly there. */
ASM_FUNC(func_L01_0055D508,
    ".LL01_0055D508_next_double:\n"
    "    ld $1, 0x0($4)\n"
    "    addi $4, $4, 0x8\n"
    "    ld $2, 0x0($5)\n"
    "    addi $5, $5, 0x8\n"
    "    bne $1, $2, .LL01_0055D508_differ\n"
    "    addi $6, $6, -0x8\n"
    "    bgtz $6, .LL01_0055D508_next_double\n"
    "    nop\n"
    "    jr $31\n"
    "    addi $2, $0, 0x1\n"
    ".LL01_0055D508_differ:\n"
    "    jr $31\n"
    "    addi $2, $0, 0x0\n"
);
