#include "asm_func.h"

/* Delay in pairs of ticks.
 * Retail has six deliberate nops and a trapping addi in the delay slot.
 * No stack frame. The matching RAC3 PAL routine func_0038CB50
 * is marked handwritten in src/frontbin/38CA08.c. */
ASM_FUNC(func_004535E0,
    ".Ldelay:\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    bgtz $4, .Ldelay\n"
    "    addi $4, $4, -2\n"
    "    jr $31\n"
    "    nop\n"
);
