#include "asm_func.h"

/* Copy aligned quadwords forward from $5 to $4. The byte count in $6
 * must be a positive multiple of 16. Both loads run even for a single
 * remaining quadword. The first branch skips the second store in that case.
 * Retail has no compiler prologue. As in 00453718, the loop uses assembler
 * temporary $1 as a live 128-bit payload across four instructions and
 * stores both payloads in branch delay slots, unlike SN GCC.
 * OpenRAC/rac3-decomp marks the structural PAL twin func_0038CD28
 * handwritten in src/frontbin/38CA08.c. The matching packet writers
 * 004E78D0 and 003A9390 both pass the quadword count shifted left by four. */
ASM_FUNC(func_004537D0,
    "    addu $9, $4, $6\n"
    "    addiu $4, $4, -32\n"
    "    addiu $8, $9, -16\n"
    "    addiu $9, $9, -32\n"
    ".Lcopy_pair:\n"
    "    lq $1, 0($5)\n"
    "    addiu $4, $4, 32\n"
    "    lq $2, 16($5)\n"
    "    addiu $5, $5, 32\n"
    "    beq $4, $8, .Lcopy_return\n"
    "    sq $1, 0($4)\n"
    "    bne $4, $9, .Lcopy_pair\n"
    "    sq $2, 16($4)\n"
    ".Lcopy_return:\n"
    "    jr $31\n"
    "    nop\n"
);
