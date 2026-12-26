#include "asm_func.h"

/* Clear quadwords in pairs, with an early exit for the last store.
 * Retail advances both pointers and counts with trapping addi, unlike SN GCC.
 * No stack frame. The matching RAC3 PAL routine func_0038CBA0
 * is marked handwritten in src/frontbin/38CA08.c. */
ASM_FUNC(func_00453630,
    ".Lfill:\n"
    "    sq $0, 0($4)\n"
    "    addi $5, $5, -16\n"
    "    blez $5, .Ldone\n"
    "    addi $4, $4, 16\n"
    "    sq $0, 0($4)\n"
    "    addi $5, $5, -16\n"
    "    bgtz $5, .Lfill\n"
    "    addi $4, $4, 16\n"
    ".Ldone:\n"
    "    jr $31\n"
    "    nop\n"
);
