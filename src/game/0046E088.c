#include "common.h"
#include "asm_func.h"

/* Hand eight quadwords in $16 to $23 to the vector unit ($vf16 to $vf23) and start its program at 0.
 * Hand-written: the arguments are in $16 to $23, which C keeps for the caller, and vcallms fills the delay slot of
 * the return. The second entry, func_0046E0B0, runs the programs at
 * 0xB0 and 0xF0 and fetches the results into $16 to $23; the routines before it reach it with a branch. */
ASM_FUNC(func_0046E088,
    "    qmtc2.ni $16, $vf16\n"
    "    qmtc2.ni $17, $vf17\n"
    "    qmtc2.ni $18, $vf18\n"
    "    qmtc2.ni $19, $vf19\n"
    "    qmtc2.ni $20, $vf20\n"
    "    qmtc2.ni $21, $vf21\n"
    "    qmtc2.ni $22, $vf22\n"
    "    qmtc2.ni $23, $vf23\n"
    "    jr $31\n"
    "    vcallms 0x0\n"
    "    .globl func_0046E0B0\n"
    "func_0046E0B0:\n"
    "    vcallms 0xB0\n"
    "    vcallms 0xF0\n"
    "    qmfc2.ni $16, $vf16\n"
    "    qmfc2.ni $17, $vf17\n"
    "    qmfc2.ni $18, $vf18\n"
    "    qmfc2.ni $19, $vf19\n"
    "    qmfc2.ni $20, $vf20\n"
    "    qmfc2.ni $21, $vf21\n"
    "    qmfc2.ni $22, $vf22\n"
    "    nop\n"
    "    jr $31\n"
    "    qmfc2.ni $23, $vf23\n"
);
