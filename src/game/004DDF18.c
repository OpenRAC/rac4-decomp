#include "common.h"
#include "asm_func.h"

/* Project $5 points at $4 to the screen: x and y stay floats (plus the offset in $vf31), z and w become the
 * fixed-point x, y and depth.
 * Hand-written: it reads the screen scale, offset and shift from $vf28, $vf29 and $vf31, where its caller left them,
 * $1 is an ordinary value, and vftoi4 fills the delay slot of the loop. No C call can pass arguments that way. */
ASM_FUNC(func_004DDF18,
    "    lqc2 $vf15, 0x0($4)\n"
    "    nop\n"
    "    vdiv Q, $vf0w, $vf15w\n"
    "    vmula.xyz ACC, $vf28, $vf15\n"
    "    vmaddw.xyz $vf16, $vf29, $vf15w\n"
    "    vwaitq\n"
    "    vmulq.xyz $vf17, $vf16, Q\n"
    "    lqc2 $vf15, 0x10($4)\n"
    "    vnop\n"
    "    vdiv Q, $vf0w, $vf15w\n"
    "    vftoi4.xyz $vf18, $vf17\n"
    ".L004DDF18_next_point:\n"
    "    vmula.xyz ACC, $vf28, $vf15\n"
    "    vmaddw.xyz $vf16, $vf29, $vf15w\n"
    "    vadd.xy $vf19, $vf17, $vf31\n"
    "    qmfc2.ni $1, $vf18\n"
    "    lqc2 $vf15, 0x20($4)\n"
    "    pcpyud $2, $1, $0\n"
    "    vmulq.xyz $vf17, $vf16, Q\n"
    "    addiu $4, $4, 0x10\n"
    "    sqc2 $vf19, -0x10($4)\n"
    "    pexch $1, $1\n"
    "    sw $1, -0x8($4)\n"
    "    addiu $5, $5, -0x1\n"
    "    vdiv Q, $vf0w, $vf15w\n"
    "    sw $2, -0x4($4)\n"
    "    bne $5, $0, .L004DDF18_next_point\n"
    "    vftoi4.xyz $vf18, $vf17\n"
    "    jr $31\n"
    "    nop\n"
);
