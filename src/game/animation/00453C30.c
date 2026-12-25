#include "common.h"
#include "asm_func.h"

/* Remainder of $f12 divided by $f13, by the vector unit.
 * Hand-written: $1 carries the dividend and the result ($at is never a value in compiled code), and its vector
 * registers are $vf15 to $vf17, where compiled code starts at $vf1.
 * rac3's func_L01_0040F518 is the same routine and is assembly there (levels/shared/gameplay/fast_fmod.c). */
ASM_FUNC(func_00453C30,
    "    mfc1 $1, $f12\n"
    "    mfc1 $2, $f13\n"
    "    qmtc2.ni $1, $vf15\n"
    "    qmtc2.ni $2, $vf16\n"
    "    vdiv Q, $vf15x, $vf16x\n"
    "    vwaitq\n"
    "    vaddq.x $vf15, $vf0, Q\n"
    "    vftoi0.x $vf17, $vf15\n"
    "    vitof0.x $vf17, $vf17\n"
    "    vsub.x $vf15, $vf15, $vf17\n"
    "    vmul.x $vf15, $vf15, $vf16\n"
    "    qmfc2.ni $1, $vf15\n"
    "    jr $31\n"
    "    mtc1 $1, $f0\n"
);
