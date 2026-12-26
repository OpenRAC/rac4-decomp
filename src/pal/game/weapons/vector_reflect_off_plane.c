#include "common.h"
#include "asm_func.h"

/* Mirror the vector $4 on the plane through the origin with the normal $5 (normalized here) when it lies on the
 * back of it; the other case leaves through the branch to the next function, which returns $4 unchanged.
 * Hand-written: its vector registers start at $vf15, where compiled code starts at $vf1, the sign test shifts
 * the low word up in $1, the assembler's own register, the branch to the end has an empty delay slot, and both
 * products share one ACC sum of ones in $vf17. */
ASM_FUNC(func_004FF150__pal,
    "    qmtc2.ni $4, $vf15\n"
    "    qmtc2.ni $5, $vf16\n"
    "    vsub.xyz $vf15, $vf0, $vf15\n"
    "    vaddw.xyz $vf17, $vf0, $vf0w\n"
    "    vmul.xyz $vf18, $vf16, $vf16\n"
    "    vadday.x ACC, $vf18, $vf18y\n"
    "    vmaddz.x $vf18, $vf17, $vf18z\n"
    "    vrsqrt Q, $vf0w, $vf18x\n"
    "    vwaitq\n"
    "    vmulq.xyz $vf16, $vf16, Q\n"
    "    vmul.xyz $vf18, $vf15, $vf16\n"
    "    vadday.x ACC, $vf18, $vf18y\n"
    "    vmaddz.x $vf18, $vf17, $vf18z\n"
    "    qmfc2.ni $1, $vf18\n"
    "    dsll32 $1, $1, 0\n"
    "    vmulx.xyz $vf16, $vf16, $vf18x\n"
    "    bltz $1, .L004FF150_end\n"
    "    nop\n"
    "    vsub.xyz $vf16, $vf16, $vf15\n"
    "    vadd.xyz $vf16, $vf16, $vf16\n"
    "    vadd.xyz $vf15, $vf15, $vf16\n"
    "    qmfc2.ni $2, $vf15\n"
    "    jr $31\n"
    "    nop\n"
    ".L004FF150_end:\n"
);
