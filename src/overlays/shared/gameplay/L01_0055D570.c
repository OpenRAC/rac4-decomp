#include "common.h"
#include "asm_func.h"

/* Do the spheres at $4 and $5 (radius in w) overlap? Returns 1 or 0.
 * Hand-written: it returns its constants with trapping addi, which SN GCC never emits, and its vector registers start at $vf15, where compiled code starts at $vf1.
 * rac3's func_L01_0040E5D8 is the same routine and is assembly there (levels/shared/gameplay/dist2.c). */
ASM_FUNC(func_L01_0055D570,
    "    lqc2 $vf15, 0x0($4)\n"
    "    lqc2 $vf16, 0x0($5)\n"
    "    vsub.xyz $vf17, $vf15, $vf16\n"
    "    vadd.w $vf18, $vf15, $vf16\n"
    "    vaddw.xyz $vf19, $vf0, $vf0w\n"
    "    nop\n"
    "    vmul.xyz $vf17, $vf17, $vf17\n"
    "    vmul.w $vf18, $vf18, $vf18\n"
    "    vaddax.y ACC, $vf17, $vf17x\n"
    "    vmaddaz.y ACC, $vf19, $vf17z\n"
    "    vmsubw.y $vf17, $vf19, $vf18w\n"
    "    qmfc2.ni $2, $vf17\n"
    "    bgez $2, .LL01_0055D570_apart\n"
    "    nop\n"
    "    jr $31\n"
    "    addi $2, $0, 0x1\n"
    ".LL01_0055D570_apart:\n"
    "    jr $31\n"
    "    addi $2, $0, 0x0\n"
);
