#include "asm_func.h"

/* Update the COP0 data address and mask with $4 and $5.
 * Retail brackets the register writes with sync and sync.p and
 * opens no stack frame. SN GCC cannot emit mtdab or mtdabm from C.
 * OpenRAC/rac3-decomp marks the PAL twin func_003A0CC8 in
 * src/frontbin/3A0C00.c as handwritten assembly. */
ASM_FUNC(func_0046A1C0,
    "    sync\n"
    "    mfc0 $8, $24\n"
    "    lui $9, 0xFC2\n"
    "    ori $9, $9, 0x7FF8\n"
    "    and $8, $8, $9\n"
    "    mtc0 $8, $24\n"
    "    sync.p\n"
    "    mtdab $4\n"
    "    mtdabm $5\n"
    "    lui $9, 0x2038\n"
    "    or $8, $8, $9\n"
    "    mtc0 $8, $24\n"
    "    sync.p\n"
    "    jr $31\n"
    "    nop\n"
);
