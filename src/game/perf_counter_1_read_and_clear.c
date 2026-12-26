#include "asm_func.h"

/* Read and clear performance counter 1, then restore the control
 * register. Retail uses COP0 transfers and sync.p without a stack
 * frame. SN GCC cannot emit the counter operations from C.
 * OpenRAC/rac3-decomp marks the PAL twin func_003A0C40 in
 * src/frontbin/3A0C00.c as handwritten assembly. */
ASM_FUNC(func_0046A138,
    "    mfc0 $4, $25\n"
    "    lui $3, 8\n"
    "    addi $3, $3, 0x200\n"
    "    mtc0 $3, $25\n"
    "    nop\n"
    "    mfpc $2, 1\n"
    "    mtpc $0, 1\n"
    "    sync.p\n"
    "    mtc0 $4, $25\n"
    "    jr $31\n"
    "    nop\n"
);
