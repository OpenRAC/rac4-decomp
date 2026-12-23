#include "asm_func.h"

/* Poll the to-scratchpad DMA channel until its start bit clears.
 * Retail has no stack frame. SN GCC does not hold a live address in
 * $1 across a polling loop with a separate absolute back jump.
 * OpenRAC/rac3-decomp marks the PAL twin func_003A0180 in
 * src/frontbin/3A0180.c as handwritten assembly. */
ASM_FUNC(func_00469800,
    "    lui $1, %hi(D_10000000)\n"
    "    ori $1, $1, %lo(D_10000000 + 0xD400)\n"
    ".Lpoll_channel:\n"
    "    lw $2, 0($1)\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    andi $2, $2, 0x100\n"
    "    nop\n"
    "    beq $2, $0, .Lready\n"
    "    nop\n"
    "    j .Lpoll_channel\n"
    "    nop\n"
    ".Lready:\n"
    "    jr $31\n"
    "    nop\n"
);
