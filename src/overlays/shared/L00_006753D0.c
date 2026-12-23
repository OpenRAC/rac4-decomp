#include "asm_func.h"

/* Wait for DMA to the scratchpad, polling bit 8 of the channel
 * started by the transfer helper. Restore the scratchpad base in
 * $31 in the return delay slot. Retail has no compiler frame. SN GCC
 * does not use $1 as a loop variable or return a pointer in $31.
 * OpenRAC/rac3-decomp marks the corresponding 40-byte helper
 * func_003DE858 in src/frontbin/3D9E28.c as handwritten. */
ASM_FUNC(func_L00_006753D0,
    ".Lwait_to_spr_8A40:\n"
    "    lw $1, -0x2C00($4)\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    andi $1, $1, 0x100\n"
    "    nop\n"
    "    bne $1, $0, .Lwait_to_spr_8A40\n"
    "    nop\n"
    "    jr $31\n"
    "    lui $31, %hi(D_70000000)\n"
);
