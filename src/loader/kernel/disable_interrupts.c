#include "common.h"
#include "asm_func.h"

/* Turn interrupts off and wait until they are; returns 1 if they were on, else 0.
 * Assembly in rac3-decomp too (func_00802588 of its i5bootn, the same instructions): di, sync.p and mfc0 Status in
 * a loop that is padded with nops, which SN GCC never emits. */
ASM_FUNC(func_00802588,
    "    mfc0 $3, $12\n"
    "    lui $2, 0x1\n"
    "    and $3, $3, $2\n"
    "    beq $3, $0, .L008025CC\n"
    "    sltu $4, $0, $3\n"
    "    nop\n"
    ".L008025A0:\n"
    "    di\n"
    "    sync.p\n"
    "    mfc0 $2, $12\n"
    "    lui $3, 0x1\n"
    "    and $2, $2, $3\n"
    "    nop\n"
    "    nop\n"
    "    bne $2, $0, .L008025A0\n"
    "    nop\n"
    "    jr $31\n"
    "    daddu $2, $4, $0\n"
    ".L008025CC:\n"
    "    daddu $4, $0, $0\n"
    "    jr $31\n"
    "    daddu $2, $4, $0\n"
);
