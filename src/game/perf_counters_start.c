#include "asm_func.h"

/* Select the performance counter control settings used by the
 * neighboring counter readers. Retail opens no stack frame and uses
 * trapping addi followed by mtc0, which SN GCC cannot emit from C.
 * OpenRAC/rac3-decomp marks the PAL twin func_003A0C00 in
 * src/frontbin/3A0C00.c as handwritten assembly. */
ASM_FUNC(func_0046A0F8,
    "    lui $3, 8\n"
    "    addi $3, $3, 0x200\n"
    "    mtc0 $3, $25\n"
    "    jr $31\n"
    "    nop\n"
);
