#include "asm_func.h"

/* Tick a signed counter and distinguish idle, running and expired.
 * Retail uses pmaxw in the branch delay slot and trapping addi on $at.
 * No stack frame. The matching RAC3 PAL routine func_0038CAD0
 * is marked handwritten in src/frontbin/38CA08.c. */
ASM_FUNC(func_004534D0,
    "    lw $1, 0($4)\n"
    "    addi $2, $0, 1\n"
    "    beq $1, $0, .Ldone\n"
    "    pmaxw $1, $1, $2\n"
    "    addi $1, $1, -1\n"
    "    addi $2, $0, 0\n"
    "    bgtz $1, .Ldone\n"
    "    sw $1, 0($4)\n"
    "    addi $2, $0, 2\n"
    "    nop\n"
    ".Ldone:\n"
    "    jr $31\n"
    "    nop\n"
);
