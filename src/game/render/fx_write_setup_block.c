#include "asm_func.h"

/* Reserve five quadwords with func_0044C5E8 and fill the payload
 * returned in $1 with two GIF tags and data from $18 + 0x70..0x88.
 * There is no compiler prologue. Instead of spilling the return address,
 * it uses pexew on $31 around the call. SN GCC does not generate that
 * sequence or the paired qmfc2 transfers to $0. OpenRAC/rac3-decomp
 * marks PAL func_003D3360 in src/frontbin/3D2DA0.c as hand-written. */
ASM_FUNC(func_0044C568,
    "    pexew $31, $31\n"
    "    qmfc2.ni $0, $vf0\n"
    "    jal func_0044C5E8\n"
    "    addi $4, $0, 5\n"
    "    lui $8, 0x2400\n"
    "    ld $10, 0x70($18)\n"
    "    dsll32 $8, $8, 0\n"
    "    ld $11, 0x78($18)\n"
    "    ori $8, $8, 1\n"
    "    ori $9, $0, 0x68\n"
    "    pcpyld $10, $11, $10\n"
    "    ld $12, 0x80($18)\n"
    "    pcpyld $8, $9, $8\n"
    "    sq $10, 0x10($1)\n"
    "    sq $8, 0($1)\n"
    "    ori $11, $0, 0x14\n"
    "    pcpyld $12, $11, $12\n"
    "    ld $10, 0x88($18)\n"
    "    lui $8, 0x2000\n"
    "    ori $9, $0, 0xEE\n"
    "    dsll32 $8, $8, 0\n"
    "    ori $11, $0, 0x42\n"
    "    ori $8, $8, 0x8001\n"
    "    nop\n"
    "    pcpyld $8, $9, $8\n"
    "    sq $12, 0x30($1)\n"
    "    pcpyld $10, $11, $10\n"
    "    sq $8, 0x20($1)\n"
    "    pexew $31, $31\n"
    "    qmfc2.ni $0, $vf0\n"
    "    jr $31\n"
    "    sq $10, 0x40($1)\n"
);
