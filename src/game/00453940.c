#include "asm_func.h"

/* Return the sine approximation for $f12. VU0 slot 401 enters the
 * range reduction and odd polynomial directly, keeping the input phase.
 * The interlocked VF15 read supplies $f0 in the return delay slot.
 * Retail opens no frame. SN GCC cannot emit this vcallms sequence via $1.
 * OpenRAC/rac3-decomp marks PAL func_0038D0B0 in src/frontbin/38D098.c
 * as handwritten. It is the second unary float entry in the unique
 * 24/24/152/280 run. The fingerprints differ. */
ASM_FUNC(func_00453940,
    "    .equ .Lsin_vf15, 401 * 8\n"
    "    mfc1 $1, $f12\n"
    "    qmtc2.ni $1, $vf15\n"
    "    vcallms .Lsin_vf15\n"
    "    qmfc2.i $1, $vf15\n"
    "    jr $31\n"
    "    mtc1 $1, $f0\n"
);
