#include "common.h"
#include "asm_func.h"

/* Write $4 rows of a tube: the ring positions, from the matrix that func_L00_005B4DD8 left in $vf20 to $vf23, to $6 in
 * steps of 32 bytes, the colour $5 to $7 in steps of 8 and $f13 to 4($8) in steps of 16.
 * ($f12, $f14) is the first direction, which is turned by $vf30 and $vf31 after each point.
 * Hand-written: it reads $vf20 to $vf23, $vf30 and $vf31, which no C call passes, packs
 * $1 as a value ($at is never one in compiled code), and has a vnop in its loop. */
ASM_FUNC(func_L00_005B4E08,
    "    mfc1 $1, $f12\n"
    "    mfc1 $2, $f14\n"
    "    pcpyld $1, $2, $1\n"
    "    mfc1 $9, $f13\n"
    "    qmtc2.ni $1, $vf15\n"
    "    addiu $6, $6, -0x20\n"
    "    vmove.yw $vf15, $vf0\n"
    "    nop\n"
    "    vmulaz.xyzw ACC, $vf22, $vf15z\n"
    "    vmaddw.xyzw $vf24, $vf23, $vf0w\n"
    ".LL00_005B4E08_next_point:\n"
    "    vmulaw.xyzw ACC, $vf24, $vf0w\n"
    "    sw $5, 0x0($7)\n"
    "    vmaddax.xyzw ACC, $vf20, $vf15x\n"
    "    addiu $7, $7, 0x8\n"
    "    vmaddy.xyzw $vf16, $vf21, $vf15y\n"
    "    sw $9, 0x4($8)\n"
    "    vmulax.xy ACC, $vf30, $vf15x\n"
    "    addiu $8, $8, 0x10\n"
    "    vmaddy.xy $vf15, $vf31, $vf15y\n"
    "    addiu $4, $4, -0x1\n"
    "    vnop\n"
    "    addiu $6, $6, 0x20\n"
    "    bne $4, $0, .LL00_005B4E08_next_point\n"
    "    sqc2 $vf16, 0x0($6)\n"
    "    jr $31\n"
    "    nop\n"
);
