#include "common.h"
#include "asm_func.h"

/* Which way do the two projected triangles in scratchpad (corners 0x20 apart, from 0x0 and from 0x10) turn?
 * Stores the sign of each at 0x70000FFE and 0x70000FFF.
 * Hand-written: $1 is an ordinary value here ($at is never one in compiled code), and its vector registers start at $vf15, where compiled code starts at $vf1,
 * and it takes both signs out of one register with srl and dsrl32. */
ASM_FUNC(func_004DDF90,
    "    lui $7, 0x7000\n"
    "    nop\n"
    "    lqc2 $vf15, 0x0($7)\n"
    "    lqc2 $vf16, 0x20($7)\n"
    "    lqc2 $vf17, 0x40($7)\n"
    "    lqc2 $vf18, 0x10($7)\n"
    "    lqc2 $vf19, 0x30($7)\n"
    "    lqc2 $vf20, 0x50($7)\n"
    "    vsub.xy $vf16, $vf16, $vf15\n"
    "    vsub.xy $vf17, $vf17, $vf15\n"
    "    vsub.xy $vf19, $vf19, $vf18\n"
    "    vsub.xy $vf20, $vf20, $vf18\n"
    "    vmulay.x ACC, $vf17, $vf16y\n"
    "    vmsuby.x $vf15, $vf16, $vf17y\n"
    "    vmulax.y ACC, $vf20, $vf19x\n"
    "    vmsubx.y $vf15, $vf19, $vf20x\n"
    "    qmfc2.ni $2, $vf15\n"
    "    srl $1, $2, 31\n"
    "    dsrl32 $2, $2, 31\n"
    "    sb $1, 0xFFE($7)\n"
    "    jr $31\n"
    "    sb $2, 0xFFF($7)\n"
);
