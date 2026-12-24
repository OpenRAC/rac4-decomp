#include "common.h"
#include "asm_func.h"

/* Limit the x and y of the vector $4 (a quadword, returned as one) to the length $f12; z and w stay.
 * Hand-written: its vector registers start at $vf20, where compiled code starts at $vf1,
 * it compares the squares as integers taken out with pextlw, pairs its branches with nops, and has two returns whose
 * delay slots hold qmfc2 and pcpyud. func_004FE080 is the same for x, y and z. */
ASM_FUNC(func_004FE028,
    "    qmtc2.ni $4, $vf20\n"
    "    mul.s $f4, $f12, $f12\n"
    "    vmul.xyzw $vf21, $vf20, $vf20\n"
    "    mfc1 $8, $f12\n"
    "    qmtc2.ni $8, $vf22\n"
    "    mfc1 $8, $f4\n"
    "    vaddy.x $vf21, $vf21, $vf21y\n"
    "    vrsqrt Q, $vf22x, $vf21x\n"
    "    qmfc2.ni $9, $vf21\n"
    "    pextlw $9, $0, $9\n"
    "    slt $10, $8, $9\n"
    "    nop\n"
    "    beq $10, $0, .L004FE028_return\n"
    "    nop\n"
    "    beq $9, $0, .L004FE028_zero\n"
    "    nop\n"
    "    vwaitq\n"
    "    vmulq.xy $vf20, $vf20, Q\n"
    ".L004FE028_return:\n"
    "    jr $31\n"
    "    qmfc2.ni $2, $vf20\n"
    ".L004FE028_zero:\n"
    "    jr $31\n"
    "    pcpyud $2, $0, $4\n"
);
