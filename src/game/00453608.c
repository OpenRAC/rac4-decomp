#include "asm_func.h"

/* Fill words in pairs, with an early exit for the last store.
 * Retail advances both pointers and counts with trapping addi, unlike SN GCC.
 * No stack frame. The matching RAC3 PAL routine func_0038CB78
 * is marked handwritten in src/frontbin/38CA08.c. */
ASM_FUNC(func_00453608,
    ".Lfill:\n"
    "    sw $5, 0($4)\n"
    "    addi $6, $6, -4\n"
    "    blez $6, .Ldone\n"
    "    addi $4, $4, 4\n"
    "    sw $5, 0($4)\n"
    "    addi $6, $6, -4\n"
    "    bgtz $6, .Lfill\n"
    "    addi $4, $4, 4\n"
    ".Ldone:\n"
    "    jr $31\n"
    "    nop\n"
);
