#include "asm_func.h"

/* Compare the buffers in $4 and $5 in eight-byte blocks. Return 0 on
 * the first difference and 1 if all blocks match. The loop reads one
 * full block before testing the remaining byte count in $6.
 * PAL opens no stack frame and uses $1 for the first doubleword.
 * SN GCC does not emit trapping addi for both pointer increments,
 * the count update and the two return values in the jr delay slots.
 * OpenRAC/rac3-decomp marks the PAL twin func_L03_003FB6C8 as
 * hand-written in src/levels/shared/L03_003FB6C8.c. */
ASM_FUNC(func_L01_005600E8,
    ".Lcompare_block:\n"
    "    ld $1, 0($4)\n"
    "    addi $4, $4, 8\n"
    "    ld $2, 0($5)\n"
    "    addi $5, $5, 8\n"
    "    bne $1, $2, .Ldifferent\n"
    "    addi $6, $6, -8\n"
    "    bgtz $6, .Lcompare_block\n"
    "    nop\n"
    "    jr $31\n"
    "    addi $2, $0, 1\n"
    ".Ldifferent:\n"
    "    jr $31\n"
    "    addi $2, $0, 0\n"
);
