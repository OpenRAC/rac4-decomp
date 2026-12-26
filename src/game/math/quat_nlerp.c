#include "common.h"
#include "asm_func.h"

/* Blend quaternion $4 towards $5 by the fraction $f12, the short way round, and normalise it.
 * The quaternions come in, and the result goes out, as quadwords in registers.
 * Hand-written: it writes the fraction to the vector unit's I register with ctc2, a vector instruction fills the
 * annulled slot of the branch and qmfc2 that of the return, and its vector registers start at $vf15, where compiled code starts at $vf1. */
ASM_FUNC(func_004FE2B0,
    "    vmaxw.xyzw $vf23, $vf0, $vf0w\n"
    "    mfc1 $8, $f12\n"
    "    qmtc2.ni $4, $vf15\n"
    "    qmtc2.ni $5, $vf16\n"
    "    vmul.xyzw $vf17, $vf15, $vf16\n"
    "    vadday.x ACC, $vf17, $vf17y\n"
    "    vmaddaz.x ACC, $vf23, $vf17z\n"
    "    vmaddw.x $vf17, $vf23, $vf17w\n"
    "    ctc2.ni $8, $vi21\n"
    "    vaddax.xyzw ACC, $vf15, $vf0x\n"
    "    vmsubai.xyzw ACC, $vf15, I\n"
    "    qmfc2.ni $9, $vf17\n"
    "    srl $9, $9, 31\n"
    "    andi $9, $9, 0x1\n"
    "    beql $9, $0, .L004FE2B0_blended\n"
    "    vmaddi.xyzw $vf16, $vf16, I\n"
    "    vmsubi.xyzw $vf16, $vf16, I\n"
    ".L004FE2B0_blended:\n"
    "    vmul.xyzw $vf17, $vf16, $vf16\n"
    "    vadday.x ACC, $vf17, $vf17y\n"
    "    vmaddaz.x ACC, $vf23, $vf17z\n"
    "    vmaddw.x $vf17, $vf23, $vf17w\n"
    "    vrsqrt Q, $vf0w, $vf17x\n"
    "    vwaitq\n"
    "    vmulq.xyzw $vf16, $vf16, Q\n"
    "    jr $31\n"
    "    qmfc2.ni $2, $vf16\n"
);
