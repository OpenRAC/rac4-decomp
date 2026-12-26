#include "common.h"
#include "asm_func.h"

/* Switch the processor to kernel mode: clear the mode bits of the coprocessor's Status register and set the new ones.
 * Hand-written: it works in $8 though $2 is free, sets the mode with ori, xori and ori (a compiler has no use for
 * three steps, or for one that adds 0x0), and mfc0, mtc0 and sync.p have no form in C. */
ASM_FUNC(func_0046A228,
    "    mfc0 $8, $12\n"
    "    ori $8, $8, 0x18\n"
    "    xori $8, $8, 0x18\n"
    "    ori $8, $8, 0x0\n"
    "    mtc0 $8, $12\n"
    "    sync.p\n"
    "    jr $31\n"
    "    nop\n"
);
