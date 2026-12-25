#include "asm_func.h"

/* Blend four unsigned color bytes as (1 - t) * $4 + t * $5, with t
 * in $f12. Truncate each lane and return its low byte packed in $2.
 * Retail has no compiler prologue. SN GCC cannot generate this MMI unpack,
 * VU0 accumulator blend and ppacb in the return delay slot. OpenRAC/rac3-decomp
 * marks the 72-byte PAL counterpart func_0038DBD8 in
 * src/frontbin/38DBD8.c as handwritten. Its argument registers and
 * position after the angle routines agree, but the fingerprints differ. */
ASM_FUNC(func_00453C68,
    "    pextlb $4, $0, $4\n"
    "    mfc1 $1, $f12\n"
    "    pextlh $4, $0, $4\n"
    "    pextlb $5, $0, $5\n"
    "    pextlh $5, $0, $5\n"
    "    qmtc2.ni $1, $vf15\n"
    "    qmtc2.ni $4, $vf16\n"
    "    qmtc2.ni $5, $vf17\n"
    "    vsubx.w $vf15, $vf0, $vf15x\n"
    "    vitof0.xyzw $vf16, $vf16\n"
    "    vitof0.xyzw $vf17, $vf17\n"
    "    vmulaw.xyzw ACC, $vf16, $vf15w\n"
    "    vmaddx.xyzw $vf15, $vf17, $vf15x\n"
    "    vftoi0.xyzw $vf15, $vf15\n"
    "    qmfc2.ni $2, $vf15\n"
    "    ppach $2, $0, $2\n"
    "    jr $31\n"
    "    ppacb $2, $0, $2\n"
);
