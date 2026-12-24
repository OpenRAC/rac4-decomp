#include "common.h"
#include "asm_func.h"

/* Write to $4 the point of the segment from $5 to $6 that is closest to $7. Returns in $f0 where along the segment
 * the point lies, before it is held between 0 and 1.
 * Hand-written: it passes a float through $8 though $2 is free, has a nop between two vector instructions that
 * need none, returns with the result set three vector instructions before the end, and uses $vf24 for its ones
 * while $vf9 is free. rac3's func_003D2D40 is the same routine and is one block of assembly there. */
ASM_FUNC(func_0044BF48,
    "    vaddw.xyz $vf24, $vf0, $vf0w\n"
    "    lqc2 $vf1, 0x0($5)\n"
    "    lqc2 $vf2, 0x0($6)\n"
    "    lqc2 $vf3, 0x0($7)\n"
    "    vsub.xyz $vf4, $vf2, $vf1\n"
    "    vsub.xyz $vf5, $vf3, $vf1\n"
    "    vmul.xyz $vf6, $vf4, $vf4\n"
    "    vmul.xyz $vf7, $vf4, $vf5\n"
    "    vadday.x ACC, $vf6, $vf6y\n"
    "    vmaddz.x $vf6, $vf24, $vf6z\n"
    "    vadday.x ACC, $vf7, $vf7y\n"
    "    vmaddz.x $vf7, $vf24, $vf7z\n"
    "    vdiv Q, $vf7x, $vf6x\n"
    "    vwaitq\n"
    "    vaddq.x $vf8, $vf0, Q\n"
    "    vminiw.x $vf7, $vf8, $vf0w\n"
    "    qmfc2.ni $8, $vf8\n"
    "    nop\n"
    "    vmaxx.x $vf7, $vf7, $vf0x\n"
    "    mtc1 $8, $f0\n"
    "    vmulax.xyz ACC, $vf4, $vf7x\n"
    "    vmaddw.xyz $vf1, $vf1, $vf0w\n"
    "    jr $31\n"
    "    sqc2 $vf1, 0x0($4)\n"
);
