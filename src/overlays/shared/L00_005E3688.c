#include "common.h"
#include "asm_func.h"

/* The light direction of object $4, written to $5: one entry of the table at D_00245080, or a blend of two with
 * the weight in the third byte of the word at +0x38.
 * Hand-written: it adds addresses with trapping add, which SN GCC never emits, and $1 holds an address. rac3's
 * func_L01_0043BA48 is the same routine and is assembly there. */
ASM_FUNC(func_L00_005E3688,
    "    ld $4, 0x38($4)\n"
    "    lui $6, %hi(D_00245080)\n"
    "    addiu $6, $6, %lo(D_00245080)\n"
    "    nop\n"
    "    andi $1, $4, 0xFF\n"
    "    srl $2, $4, 8\n"
    "    srl $3, $4, 16\n"
    "    andi $2, $2, 0xFF\n"
    "    andi $3, $3, 0xFF\n"
    "    sll $1, $1, 6\n"
    "    bgtz $3, .LL00_005E3688_blend\n"
    "    sll $2, $2, 6\n"
    "    add $1, $1, $6\n"
    "    lqc2 $vf15, 0x10($1)\n"
    "    jr $31\n"
    "    sqc2 $vf15, 0x0($5)\n"
    ".LL00_005E3688_blend:\n"
    "    sll $3, $3, 4\n"
    "    add $1, $1, $6\n"
    "    qmtc2.ni $3, $vf17\n"
    "    add $2, $2, $6\n"
    "    lqc2 $vf15, 0x10($1)\n"
    "    lqc2 $vf16, 0x10($2)\n"
    "    vitof12.x $vf17, $vf17\n"
    "    vsubx.w $vf17, $vf0, $vf17x\n"
    "    vmulaw.xyz ACC, $vf15, $vf17w\n"
    "    vmaddx.xyz $vf15, $vf16, $vf17x\n"
    "    jr $31\n"
    "    sqc2 $vf15, 0x0($5)\n"
);
