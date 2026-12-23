#include "asm_func.h"

/* Wrap an angle difference by one turn.
 * Retail tests the original angle again in the first FP branch delay slot.
 * No stack frame. The matching RAC3 PAL routine func_0038DB00
 * is marked handwritten in src/frontbin/38DAB8.c. */
ASM_FUNC(func_00453B58,
    "    sub.s $f0, $f12, $f13\n"
    "    lui $1, 0x4049\n"
    "    lui $2, 0xc049\n"
    "    ori $1, $1, 0x0fdb\n"
    "    ori $2, $2, 0x0fdb\n"
    "    mtc1 $1, $f14\n"
    "    c.lt.s $f0, $f14\n"
    "    mtc1 $2, $f15\n"
    "    bc1t .Llower\n"
    "    c.lt.s $f0, $f15\n"
    "    sub.s $f0, $f0, $f14\n"
    "    sub.s $f0, $f0, $f14\n"
    ".Llower:\n"
    "    bc1f .Ldone\n"
    "    nop\n"
    "    add.s $f0, $f0, $f14\n"
    "    add.s $f0, $f0, $f14\n"
    ".Ldone:\n"
    "    jr $31\n"
    "    nop\n"
);
