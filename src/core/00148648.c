#include "common.h"
#include "asm_func.h"

/* Dot product of two arrays of floats: $4 and $5, $6 = count (3 or more). Returns it in $f0.
 * Hand-written: it sums in the accumulator with mula.s and madda.s, which SN GCC never emits, and the last loads are
 * paired with nops by hand. */
ASM_FUNC(func_00148648,
    "    lwc1 $f0, 0x0($4)\n"
    "    addiu $4, $4, 0x4\n"
    "    lwc1 $f1, 0x0($5)\n"
    "    addiu $5, $5, 0x4\n"
    "    addiu $6, $6, -0x2\n"
    "    mula.s $f0, $f1\n"
    ".L00148648_next:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    addiu $4, $4, 0x4\n"
    "    lwc1 $f1, 0x0($5)\n"
    "    addiu $5, $5, 0x4\n"
    "    addiu $6, $6, -0x1\n"
    "    madda.s $f0, $f1\n"
    "    bgtz $6, .L00148648_next\n"
    "    nop\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    nop\n"
    "    lwc1 $f1, 0x0($5)\n"
    "    nop\n"
    "    jr $31\n"
    "    madd.s $f0, $f0, $f1\n"
);
