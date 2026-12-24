#include "common.h"
#include "asm_func.h"

/* Make the matrix at $4 a turn by the angle $f12 about the x axis, its last row (0, 0, 0, 1) included.
 * Hand-written: it keeps $31 in $25 over a call and has no frame, moves it with trapping addi, which SN GCC never
 * emits, and takes two results from func_004FE148, in $f1 and $f2, where a C function returns one, in $f0. */
ASM_FUNC(func_004FE178,
    "    addi $25, $31, 0x0\n"
    "    sq $0, 0x0($4)\n"
    "    lui $5, 0x3F80\n"
    "    sq $0, 0x10($4)\n"
    "    sq $0, 0x20($4)\n"
    "    sqc2 $vf0, 0x30($4)\n"
    "    jal func_004FE148\n"
    "    sw $5, 0x0($4)\n"
    "    neg.s $f4, $f1\n"
    "    swc1 $f2, 0x14($4)\n"
    "    swc1 $f1, 0x18($4)\n"
    "    nop\n"
    "    addi $31, $25, 0x0\n"
    "    swc1 $f4, 0x24($4)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x28($4)\n"
);
