#include "common.h"
#include "asm_func.h"

/* Turn the $4 scales from scratchpad 0x70002000 on, one quadword each, into scale matrices from 0x70000000 on.
 * Hand-written: $1 carries a constant into $vf20 ($at is never a value in compiled code), $vi0 is converted to
 * clear a w lane, the vector registers are $vf16, $vf20 and $vf21, where compiled code starts at $vf1, and the rows
 * are stored in the middle of the loop's own arithmetic, the last one in its delay slot. */
ASM_FUNC(func_0046DAF8,
    "    lui $1, 0x4D80\n"
    "    lui $3, 0x7000\n"
    "    qmtc2.ni $1, $vf20\n"
    "    ori $2, $3, 0x2000\n"
    "    vaddx.xyz $vf20, $vf0, $vf20x\n"
    "    addiu $3, $3, -0x40\n"
    "    vmfir.w $vf20, $vi0\n"
    "    lui $8, 0x4780\n"
    "    qmtc2.ni $8, $vf21\n"
    "    nop\n"
    ".L0046DAF8_next_matrix:\n"
    "    lqc2 $vf16, 0x0($2)\n"
    "    addiu $2, $2, 0x10\n"
    "    vmulx.xyz $vf16, $vf16, $vf21x\n"
    "    sqc2 $vf0, 0x40($3)\n"
    "    sqc2 $vf20, 0x50($3)\n"
    "    addiu $4, $4, -0x1\n"
    "    sqc2 $vf16, 0x60($3)\n"
    "    addiu $3, $3, 0x40\n"
    "    bne $4, $0, .L0046DAF8_next_matrix\n"
    "    sqc2 $vf16, 0x30($3)\n"
    "    jr $31\n"
    "    nop\n"
);
