#include "asm_func.h"

/* Wait for the transfer to scratchpad to finish. The caller supplies
 * the DMA register base in $4 and starts the transfer with bit 8 set.
 * PAL has no compiler prologue. The poll keeps its live value in $1
 * across three nops and masks it in place, outside SN GCC's register
 * allocation. OpenRAC/rac3-decomp marks the matching PAL twin
 * PAL's func_003DD5E8 as handwritten in src/frontbin/3D9E28.c. */
ASM_FUNC(func_L00_00673FE0,
    ".Lwait_to_spr:\n"
    "    lw $1, -0x2C00($4)\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    andi $1, $1, 0x100\n"
    "    nop\n"
    "    bne $1, $0, .Lwait_to_spr\n"
    "    nop\n"
    "    jr $31\n"
    "    nop\n"
);
