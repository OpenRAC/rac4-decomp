#include "common.h"
#include "asm_func.h"

/* Sine and cosine of the angle $f12, by the vector unit's program at 0xC60. Results in $f1 and $f2.
 * Hand-written: a C function returns one value, in $f0; the vector instructions are paired with nops by hand, and
 * prot3w and an mtc1 in the delay slot of the return split the result. */
ASM_FUNC(func_004FE148,
    "    mfc1 $8, $f12\n"
    "    qmtc2.ni $8, $vf15\n"
    "    vcallms 0xC60\n"
    "    nop\n"
    "    vnop\n"
    "    nop\n"
    "    qmfc2.ni $8, $vf15\n"
    "    nop\n"
    "    mtc1 $8, $f1\n"
    "    prot3w $9, $8\n"
    "    jr $31\n"
    "    mtc1 $9, $f2\n"
);
