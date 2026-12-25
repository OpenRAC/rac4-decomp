#include "common.h"
#include "asm_func.h"

/* Turn interrupts off and wait until they are. Returns 1 if they were on, for func_0012D470 to turn them on again.
 * di and mfc0 have no form in C, and the loop holds the two nops that the processor needs between mfc0 and the test:
 * rac3-decomp keeps the same routine as assembly (disable_interrupts). */
ASM_FUNC(func_0012D420,
    "    mfc0 $3, $12\n"
    "    lui $2, 0x1\n"
    "    and $3, $3, $2\n"
    "    beq $3, $0, .L0012D464\n"
    "    sltu $4, $0, $3\n"
    "    nop\n"
    ".L0012D438:\n"
    "    di\n"
    "    sync.p\n"
    "    mfc0 $2, $12\n"
    "    lui $3, 0x1\n"
    "    and $2, $2, $3\n"
    "    nop\n"
    "    nop\n"
    "    bne $2, $0, .L0012D438\n"
    "    nop\n"
    "    jr $31\n"
    "    daddu $2, $4, $0\n"
    ".L0012D464:\n"
    "    daddu $4, $0, $0\n"
    "    jr $31\n"
    "    daddu $2, $4, $0\n"
);
