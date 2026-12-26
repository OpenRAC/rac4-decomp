#include "common.h"
#include "asm_func.h"

/* Load the matrix at $4 into $vf20 to $vf23 and a rotation ($f12, $f13) into $vf30 = ($f12, -$f13) and
 * $vf31 = ($f13, $f12), and leave them there for the routines called next.
 * Hand-written: its results stay in vector registers, which no C function can return, and $1 is an ordinary value. */
ASM_FUNC(func_L00_005B4DD8,
    "    lqc2 $vf20, 0x0($4)\n"
    "    lqc2 $vf21, 0x10($4)\n"
    "    lqc2 $vf22, 0x20($4)\n"
    "    lqc2 $vf23, 0x30($4)\n"
    "    mfc1 $1, $f12\n"
    "    qmtc2.ni $1, $vf30\n"
    "    mfc1 $2, $f13\n"
    "    qmtc2.ni $2, $vf31\n"
    "    vaddx.y $vf31, $vf0, $vf30x\n"
    "    nop\n"
    "    jr $31\n"
    "    vsubx.y $vf30, $vf0, $vf31x\n"
);
