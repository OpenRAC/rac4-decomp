#include "common.h"
#include "asm_func.h"

/* Fast e to the power $f12: as func_00147E00, with the factor 2^23 / ln 2.
 * Hand-written: it adds in the accumulator with adda.s and madd.s, which SN GCC never emits, and leaves an integer
 * in $f0 as the float it returns. */
ASM_FUNC(func_00147E20,
    "    lui $8, 0x4DFE\n"
    "    lui $9, 0x4B39\n"
    "    mtc1 $8, $f1\n"
    "    addiu $9, $9, -0x55C5\n"
    "    adda.s $f1, $f1\n"
    "    mtc1 $9, $f2\n"
    "    madd.s $f0, $f12, $f2\n"
    "    nop\n"
    "    jr $31\n"
    "    cvt.w.s $f0, $f0\n"
);
