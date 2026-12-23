#include "asm_func.h"

/* Wait for DMA from the scratchpad, polling bit 8 of the channel
 * started by the transfer helper. Restore the scratchpad base in
 * $31 in the return delay slot. Retail has no compiler frame. SN GCC
 * does not use $1 as a loop variable or return a pointer in $31.
 * OpenRAC/rac3-decomp marks the corresponding 40-byte helper
 * func_003DAD64 in src/frontbin/3D9E28.c as handwritten. */
ASM_FUNC(func_L00_00671744,
    ".Lwait_from_spr_4DB4:\n"
    "    lw $1, -0x3000($4)\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    andi $1, $1, 0x100\n"
    "    nop\n"
    "    bne $1, $0, .Lwait_from_spr_4DB4\n"
    "    nop\n"
    "    jr $31\n"
    "    lui $31, %hi(D_70000000)\n"
);
