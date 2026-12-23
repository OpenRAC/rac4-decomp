#include "asm_func.h"

/* Wrap a radian angle in $f12 about zero and return the result in $f0.
 * For negative shifted turns the sign bit contributes -1 even at an
 * integral turn. Keep the original conversion at that boundary.
 *
 * Retail interleaves three literal loads and uses $1 for a sign correction
 * across cvt.w.s and cvt.s.w without a compiler frame. SN GCC uses a
 * separate GPR copy and 92 bytes for the C sign adjustment. The handwritten
 * func_0038DB48 in OpenRAC/rac3-decomp src/frontbin/38DAB8.c has a
 * different fingerprint. Both 88-byte routines sit between matching
 * angle difference and distance routines in every overlay. */
ASM_FUNC(func_00453BA0,
    "    lui $1, 0x3e22\n"
    "    ori $1, $1, 0xf983\n"
    "    mtc1 $1, $f1\n"
    "    lui $2, 0x3f00\n"
    "    mul.s $f12, $f12, $f1\n"
    "    lui $1, 0x40c9\n"
    "    mtc1 $2, $f2\n"
    "    ori $1, $1, 0x0fdb\n"
    "    add.s $f12, $f12, $f2\n"
    "    mtc1 $1, $f1\n"
    "    cvt.w.s $f0, $f12\n"
    "    mfc1 $1, $f12\n"
    "    sra $1, $1, 31\n"
    "    mfc1 $2, $f0\n"
    "    addu $1, $1, $2\n"
    "    nop\n"
    "    mtc1 $1, $f0\n"
    "    cvt.s.w $f0, $f0\n"
    "    sub.s $f0, $f12, $f0\n"
    "    sub.s $f0, $f0, $f2\n"
    "    jr $31\n"
    "    mul.s $f0, $f0, $f1\n"
);
