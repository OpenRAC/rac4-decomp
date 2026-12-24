#include "common.h"
#include "asm_func.h"

/* Is the point $4 (a quadword) inside the sphere at $5 (radius in w)? Returns 1 or 0.
 * Hand-written: its vector registers start at $vf20, where compiled code starts at $vf1,
 * and the sign comes down with sra and andi, which SN GCC folds into one srl. */
ASM_FUNC(func_004FE318,
    "    qmtc2.ni $4, $vf20\n"
    "    lqc2 $vf21, 0x0($5)\n"
    "    vmaxw.xyzw $vf23, $vf0, $vf0w\n"
    "    vmul.w $vf21, $vf21, $vf21\n"
    "    vsub.xyz $vf22, $vf20, $vf21\n"
    "    vmul.xyz $vf22, $vf22, $vf22\n"
    "    vadday.xyzw ACC, $vf22, $vf22y\n"
    "    vmaddz.xyzw $vf22, $vf23, $vf22z\n"
    "    vsubw.x $vf21, $vf22, $vf21w\n"
    "    qmfc2.ni $2, $vf21\n"
    "    sra $2, $2, 31\n"
    "    jr $31\n"
    "    andi $2, $2, 0x1\n"
);
