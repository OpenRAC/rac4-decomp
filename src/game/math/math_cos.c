#include "asm_func.h"

/* Return the cosine approximation for $f12. VU0 slot 399 shifts VF15.x
 * by pi/2 before the shared sine polynomial. The interlocked transfer
 * waits for the result, then the return delay slot writes $f0.
 * Retail opens no frame. SN GCC cannot emit this vcallms sequence via $1.
 * OpenRAC/rac3-decomp marks PAL func_0038D098 in src/frontbin/38D098.c
 * as handwritten. The unique 24/24/152/280 run and argument types agree
 * despite different fingerprints. */
ASM_FUNC(func_00453928,
    "    .equ .Lcos_vf15, 399 * 8\n"
    "    mfc1 $1, $f12\n"
    "    qmtc2.ni $1, $vf15\n"
    "    vcallms .Lcos_vf15\n"
    "    qmfc2.i $1, $vf15\n"
    "    jr $31\n"
    "    mtc1 $1, $f0\n"
);
