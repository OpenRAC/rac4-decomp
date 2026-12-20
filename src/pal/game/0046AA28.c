#include "asm_func.h"

/* Read performance counter 0 without resetting it. The PAL
 * leaf has no stack frame. SN GCC cannot emit mfpc from C.
 * OpenRAC/rac3-decomp marks the PAL twin func_003A0C70 in
 * src/frontbin/3A0C00.c as handwritten assembly. */
ASM_FUNC(func_0046AA28,
    "    mfpc $2, 0\n"
    "    jr $31\n"
    "    nop\n"
);
