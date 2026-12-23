#include "asm_func.h"

/* Reserve $4 quadwords after a DMA CNT tag. Write the count into
 * both the tag and its VIF DIRECT command, leave $1 at the payload
 * and advance D_00221E20 past the whole packet.
 * Retail has no compiler prologue. SN GCC does not use $1 as a payload
 * pointer or emit trapping add and addi for this pointer arithmetic.
 * OpenRAC/rac3-decomp marks the matching PAL func_003D33E0 in
 * src/frontbin/3D2DA0.c as hand-written assembly. */
ASM_FUNC(func_0044C5E8,
    "    sll $25, $4, 4\n"
    "    nop\n"
    "    .set nomacro\n"
    "    lw $1, D_00221E20\n"
    "    .set macro\n"
    "    lui $8, 0x1000\n"
    "    addi $25, $25, 16\n"
    "    or $8, $8, $4\n"
    "    sq $0, 0($1)\n"
    "    lui $9, 0x4000\n"
    "    sw $8, 0($1)\n"
    "    or $8, $8, $9\n"
    "    sw $8, 12($1)\n"
    "    add $10, $1, $25\n"
    "    addi $1, $1, 16\n"
    "    nop\n"
    "    jr $31\n"
    "    .set nomacro\n"
    "    sw $10, D_00221E20\n"
    "    .set macro\n"
);
