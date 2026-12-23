#include "asm_func.h"

/* Look up a word in the sparse table rooted at $24. At each level
 * subtract the first index and check the count. The first link counts
 * words and the second counts bytes, both from the root. Return zero
 * in $1 for a missing link or an out-of-range index.
 * Retail passes the indices in $3, $2 and $1 and uses trapping sub, add
 * and addi without a stack frame. OpenRAC/rac3-decomp marks the PAL
 * twin func_003D3C10 as handwritten in src/frontbin/3D2DA0.c. */
ASM_FUNC(func_00440FE8,
    "    lhu $4, 0($24)\n"
    "    lhu $5, 2($24)\n"
    "    sub $3, $3, $4\n"
    "    nop\n"
    "    bltz $3, .Lmissing\n"
    "    sub $5, $5, $3\n"
    "    blez $5, .Lmissing\n"
    "    sll $3, $3, 1\n"
    "    add $3, $3, $24\n"
    "    lhu $3, 4($3)\n"
    "    sll $3, $3, 2\n"
    "    nop\n"
    "    beq $3, $0, .Lmissing\n"
    "    add $3, $3, $24\n"
    "    lhu $4, 0($3)\n"
    "    lhu $5, 2($3)\n"
    "    sub $2, $2, $4\n"
    "    nop\n"
    "    bltz $2, .Lmissing\n"
    "    sub $5, $5, $2\n"
    "    blez $5, .Lmissing\n"
    "    sll $2, $2, 2\n"
    "    add $2, $2, $3\n"
    "    lw $2, 4($2)\n"
    "    beq $2, $0, .Lmissing\n"
    "    add $2, $2, $24\n"
    "    lhu $4, 0($2)\n"
    "    lhu $5, 2($2)\n"
    "    sub $1, $1, $4\n"
    "    nop\n"
    "    bltz $1, .Lmissing\n"
    "    sub $5, $5, $1\n"
    "    blez $5, .Lmissing\n"
    "    sll $1, $1, 2\n"
    "    add $1, $1, $2\n"
    "    lw $1, 4($1)\n"
    "    jr $31\n"
    "    nop\n"
    ".Lmissing:\n"
    "    jr $31\n"
    "    addi $1, $0, 0\n"
);
