#include "common.h"
#include "asm_func.h"

/* Pack the four floats at $4 into four bytes.
 * Hand-written: it takes the integers out through $1, writes $vf0 and packs with ppach and ppacb, none of which SN
 * GCC does. rac3's func_0038D058 is the same routine and is assembly there (frontbin/math/vec_set_length.c). */
ASM_FUNC(func_004538B8,
    "    lqc2 $vf15, 0x0($4)\n"
    "    nop\n"
    "    vftoi0.xyzw $vf15, $vf15\n"
    "    nop\n"
    "    qmfc2.ni $1, $vf15\n"
    "    nop\n"
    "    qmtc2.ni $0, $vf0\n"
    "    ppach $2, $0, $1\n"
    "    jr $31\n"
    "    ppacb $2, $0, $2\n"
);
