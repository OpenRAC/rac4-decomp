#include "asm_func.h"

/* Read performance counter 1 without resetting it. The PAL
 * leaf has no stack frame. SN GCC cannot emit mfpc from C.
 * OpenRAC/rac3-decomp marks the PAL twin func_003A0C80 in
 * src/frontbin/3A0C00.c as handwritten assembly. */
ASM_FUNC(func_0046AA38,
    "    mfpc $2, 1\n"
    "    jr $31\n"
    "    nop\n"
);
