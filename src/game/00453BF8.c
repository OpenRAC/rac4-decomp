#include "asm_func.h"

/* Return the shorter angular distance for a pair of wrapped angles.
 * Retail doubles the same loaded pi register with add.s instead of folding it.
 * No stack frame. The matching RAC3 PAL routine func_0038DBA0
 * is marked handwritten in src/frontbin/38DBA0.c. */
ASM_FUNC(func_00453BF8,
    "    sub.s $f0, $f12, $f13\n"
    "    lui $1, 0x4049\n"
    "    ori $1, $1, 0x0fdb\n"
    "    mtc1 $1, $f14\n"
    "    nop\n"
    "    abs.s $f0, $f0\n"
    "    c.lt.s $f0, $f14\n"
    "    nop\n"
    "    bc1t .Ldone\n"
    "    nop\n"
    "    add.s $f1, $f14, $f14\n"
    "    sub.s $f0, $f1, $f0\n"
    ".Ldone:\n"
    "    jr $31\n"
    "    nop\n"
);
