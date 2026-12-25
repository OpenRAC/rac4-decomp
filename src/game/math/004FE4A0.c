#include "common.h"
#include "asm_func.h"

/* Park $16 to $23 in $vf16 to $vf23 and start the vector unit's programs at 0xE90 and 0xE10.
 * Hand-written: it takes the caller's $16 to $23, which no compiled function reads before it saves them, and
 * leaves its results in vector registers. */
ASM_FUNC(func_004FE4A0,
    "    vcallms 0xE90\n"
    "    nop\n"
    "    qmtc2.ni $16, $vf16\n"
    "    qmtc2.ni $17, $vf17\n"
    "    qmtc2.ni $18, $vf18\n"
    "    qmtc2.ni $19, $vf19\n"
    "    qmtc2.ni $20, $vf20\n"
    "    qmtc2.ni $21, $vf21\n"
    "    qmtc2.ni $22, $vf22\n"
    "    qmtc2.ni $23, $vf23\n"
    "    vcallms 0xE10\n"
    "    nop\n"
    "    jr $31\n"
    "    vnop\n"
);
