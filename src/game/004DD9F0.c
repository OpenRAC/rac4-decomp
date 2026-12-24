#include "common.h"
#include "asm_func.h"

/* Turn the $5 points in scratchpad from 0x70000000 on into distances from planes: p - (n.x + n.y + n.z + n.w), each
 * plane part being the constant vector scaled by one lane of the quadword at $4. The results replace the points.
 * Hand-written: each point is loaded with lq into $1 ($at is never a value in compiled code), and the accumulator
 * carries the first half of the next point's sum over the branch back, which no compiled loop does. */
ASM_FUNC(func_004DD9F0,
    "    lqc2 $vf17, 0x0($4)\n"
    "    lui $10, 0x7000\n"
    "    lqc2 $vf18, -0x3DCF($28)\n"
    "    nop\n"
    "    vmulx.xyz $vf20, $vf18, $vf17x\n"
    "    vmuly.xyz $vf21, $vf18, $vf17y\n"
    "    vmulz.xyz $vf22, $vf18, $vf17z\n"
    "    vmulw.xyz $vf23, $vf18, $vf17w\n"
    "    lqc2 $vf15, 0x0($10)\n"
    "    addiu $10, $10, -0x20\n"
    "    vsuba.xyz ACC, $vf15, $vf23\n"
    "    vmsubax.xyz ACC, $vf20, $vf15x\n"
    ".L004DD9F0_next_point:\n"
    "    vmsubay.xyz ACC, $vf21, $vf15y\n"
    "    lq $1, 0x40($10)\n"
    "    vmsubz.xyz $vf16, $vf22, $vf15z\n"
    "    addiu $10, $10, 0x20\n"
    "    qmtc2.ni $1, $vf15\n"
    "    vsuba.xyz ACC, $vf15, $vf23\n"
    "    vmsubax.xyz ACC, $vf20, $vf15x\n"
    "    addiu $5, $5, -0x1\n"
    "    bne $5, $0, .L004DD9F0_next_point\n"
    "    sqc2 $vf16, 0x0($10)\n"
    "    jr $31\n"
    "    nop\n"
);
