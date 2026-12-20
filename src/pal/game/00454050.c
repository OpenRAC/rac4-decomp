#include "asm_func.h"

/* OR two quadword buffers into a third.
 * The PAL loop uses trapping addi and a qmtc2 transfer into VF0.
 * No stack frame. The matching RAC3 PAL routine func_0038CD50
 * is marked handwritten in src/frontbin/38CA08.c. */
ASM_FUNC(func_00454050,
    ".Lmerge:\n"
    "    lq $2, 0($5)\n"
    "    addi $5, $5, 16\n"
    "    lq $3, 0($6)\n"
    "    addi $6, $6, 16\n"
    "    addi $4, $4, 16\n"
    "    addi $7, $7, -16\n"
    "    por $2, $2, $3\n"
    "    qmtc2.ni $0, $vf0\n"
    "    bgtz $7, .Lmerge\n"
    "    sq $2, -16($4)\n"
    "    jr $31\n"
    "    nop\n"
);
