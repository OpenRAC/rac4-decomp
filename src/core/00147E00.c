#include "common.h"
#include "asm_func.h"

/* Fast 2 to the power $f12: the bits of the result are $f12 * 2^23 + 127 * 2^23, converted to an integer in $f0.
 * Hand-written: it adds in the accumulator with adda.s and madd.s, which SN GCC never emits, and leaves an integer
 * in $f0 as the float it returns. Its inverse is func_00147DE0, rac3's assembly func_0038CB30. */
ASM_FUNC(func_00147E00,
    "    lui $2, 0x4DFE\n"
    "    mtc1 $2, $f1\n"
    "    lui $2, 0x4B00\n"
    "    mtc1 $2, $f2\n"
    "    adda.s $f1, $f1\n"
    "    madd.s $f0, $f12, $f2\n"
    "    jr $31\n"
    "    cvt.w.s $f0, $f0\n"
);
