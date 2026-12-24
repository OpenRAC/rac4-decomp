#include "common.h"
#include "asm_func.h"

/* Is the point at $4 on the front side of the plane through $5 with the normal at $6? Returns 1 or 0.
 * Hand-written: it uses trapping addi and sub, which SN GCC never emits, and keeps the 1 in $1.
 * rac3's func_L01_0040F5B8 is the same routine and is assembly there (levels/shared/L01_0040F598.c). */
ASM_FUNC(func_L00_005BD188,
    "    lqc2 $vf15, 0x0($4)\n"
    "    lqc2 $vf16, 0x0($5)\n"
    "    lqc2 $vf17, 0x0($6)\n"
    "    vsub.xyz $vf15, $vf15, $vf16\n"
    "    vaddw.xyz $vf18, $vf0, $vf0w\n"
    "    vmul.xyz $vf15, $vf15, $vf17\n"
    "    vadday.x ACC, $vf15, $vf15y\n"
    "    vmaddz.x $vf15, $vf18, $vf15z\n"
    "    qmfc2.ni $2, $vf15\n"
    "    addi $1, $0, 0x1\n"
    "    srl $2, $2, 31\n"
    "    nop\n"
    "    jr $31\n"
    "    sub $2, $1, $2\n"
);
