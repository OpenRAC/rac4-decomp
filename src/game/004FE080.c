#include "common.h"
#include "asm_func.h"

/* Limit the vector $4 (a quadword, returned as one) to the length $f12; w stays. A zero vector stays zero.
 * Hand-written: its vector registers start at $vf20, where compiled code starts at $vf1,
 * it compares the squares as integers taken out with pextlw, swaps halves with prot3w and pcpyud, and has two
 * returns whose delay slots hold qmfc2 and pcpyud. */
ASM_FUNC(func_004FE080,
    "    qmtc2.ni $4, $vf20\n"
    "    vmaxw.xyzw $vf23, $vf0, $vf0w\n"
    "    vmul.xyzw $vf21, $vf20, $vf20\n"
    "    mul.s $f4, $f12, $f12\n"
    "    vadday.x ACC, $vf21, $vf21y\n"
    "    mfc1 $8, $f12\n"
    "    qmtc2.ni $8, $vf22\n"
    "    nop\n"
    "    vmaddz.x $vf21, $vf23, $vf21z\n"
    "    mfc1 $8, $f4\n"
    "    vrsqrt Q, $vf22x, $vf21x\n"
    "    qmfc2.ni $9, $vf21\n"
    "    pextlw $9, $0, $9\n"
    "    slt $10, $8, $9\n"
    "    beq $10, $0, .L004FE080_return\n"
    "    pcpyud $4, $0, $4\n"
    "    beq $9, $0, .L004FE080_zero\n"
    "    prot3w $4, $4\n"
    "    vwaitq\n"
    "    vmulq.xyz $vf20, $vf20, Q\n"
    ".L004FE080_return:\n"
    "    jr $31\n"
    "    qmfc2.ni $2, $vf20\n"
    ".L004FE080_zero:\n"
    "    jr $31\n"
    "    pcpyud $2, $0, $4\n"
);
