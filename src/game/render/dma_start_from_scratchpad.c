#include "asm_func.h"

/* Start a transfer from scratchpad $5 to $4 for $6 quadwords.
 * Follow the channel start with a sync and an uncached read.
 * Retail has no stack frame and uses $1 as a persistent channel base.
 * SN GCC does not issue this sync and return-slot ori into $3.
 * OpenRAC/rac3-decomp marks the PAL twin func_0038CD80 in
 * src/frontbin/38CA08.c as handwritten assembly. */
ASM_FUNC(func_00453868,
    "    lui $1, %hi(D_10000000)\n"
    "    ori $1, $1, %lo(D_10000000 + 0xD000)\n"
    "    sw $5, 0x80($1)\n"
    "    nop\n"
    "    sw $4, 0x10($1)\n"
    "    ori $2, $0, 0x100\n"
    "    sw $6, 0x20($1)\n"
    "    sw $2, 0($1)\n"
    "    lui $3, %hi(D_20100000)\n"
    "    sync\n"
    "    lw $3, %lo(D_20100000)($3)\n"
    "    nop\n"
    "    jr $31\n"
    "    ori $3, $3, 1\n"
);
