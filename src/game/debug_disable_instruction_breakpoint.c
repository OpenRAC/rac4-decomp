#include "asm_func.h"

/* Clear the top bit of COP0 register 24.
 * PAL brackets direct COP0 control register access with sync.p.
 * No stack frame. The matching RAC3 PAL routine PAL's func_003A0CA0
 * is marked handwritten in src/frontbin/3A0C00.c. */
ASM_FUNC(func_0046A198,
    "    sync.p\n"
    "    mfc0 $8, $24\n"
    "    lui $9, 0x7fff\n"
    "    ori $9, $9, 0xffff\n"
    "    and $8, $8, $9\n"
    "    mtc0 $8, $24\n"
    "    sync.p\n"
    "    jr $31\n"
    "    nop\n"
);
