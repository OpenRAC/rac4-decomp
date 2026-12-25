#include "asm_func.h"

/* Approximate asin(x) on [-1, 1]. Evaluate a cubic at |x| in the FPU
 * accumulator while VU0 computes sqrt(1 - |x|), then apply the sign to
 * pi/2 minus their product. The caller supplies the bounded argument.
 * No compiler frame. SN GCC cannot interleave adda.s/madda.s with vsqrt
 * and a fixed-latency VU0 Q read this way. OpenRAC/rac3-decomp marks
 * PAL func_0038D0C8 in src/frontbin/38D098.c as handwritten. It is the
 * 152-byte unary entry in the unique 24/24/152/280 run. Hashes differ. */
ASM_FUNC(func_00454170,
    "    lui $1, 0x3F80\n"
    "    mtc1 $0, $f13\n"
    "    mtc1 $1, $f0\n"
    "    nop\n"
    "    c.lt.s $f12, $f13\n"
    "    nop\n"
    "    bc1f .Lasin_magnitude\n"
    "    mtc1 $1, $f10\n"
    "    lui $1, 0xBF80\n"
    "    abs.s $f12, $f12\n"
    "    nop\n"
    "    mtc1 $1, $f10\n"
    ".Lasin_magnitude:\n"
    "    sub.s $f1, $f0, $f12\n"
    "    .set nomacro\n"
    "    la $1, D_0021FDE0\n"
    "    .set macro\n"
    "    mfc1 $4, $f1\n"
    "    mul.s $f2, $f12, $f12\n"
    "    qmtc2.ni $4, $vf15\n"
    "    lwc1 $f5, 4($1)\n"
    "    lwc1 $f4, 0($1)\n"
    "    vsqrt Q, $vf15x\n"
    "    mul.s $f3, $f12, $f2\n"
    "    adda.s $f4, $f13\n"
    "    madda.s $f12, $f5\n"
    "    lwc1 $f6, 8($1)\n"
    "    lwc1 $f7, 0xC($1)\n"
    "    madda.s $f2, $f6\n"
    "    madd.s $f8, $f3, $f7\n"
    "    vaddq.x $vf15, $vf0, Q\n"
    "    lui $1, 0x3FC9\n"
    "    ori $1, $1, 0x0FDB\n"
    "    mtc1 $1, $f2\n"
    "    qmfc2.ni $4, $vf15\n"
    "    mtc1 $4, $f1\n"
    "    mul.s $f9, $f8, $f1\n"
    "    sub.s $f11, $f2, $f9\n"
    "    nop\n"
    "    jr $31\n"
    "    mul.s $f0, $f10, $f11\n"
);
