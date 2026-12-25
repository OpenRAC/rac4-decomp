#include "common.h"
#include "asm_func.h"

/* Write to $4 the matrix that turns about the z axis by the angle in $f12.
 * Hand-written: it keeps its return address in $25 over the call, with trapping addi, has no stack frame, and
 * knows that func_004FE148 leaves $4 alone. */
ASM_FUNC(func_L01_00652110,
    "    addi $25, $31, 0x0\n"
    "    sq $0, 0x0($4)\n"
    "    lui $5, 0x3F80\n"
    "    sq $0, 0x10($4)\n"
    "    sq $0, 0x20($4)\n"
    "    sqc2 $vf0, 0x30($4)\n"
    "    jal func_004FE148\n"
    "    sw $5, 0x28($4)\n"
    "    neg.s $f4, $f1\n"
    "    swc1 $f2, 0x0($4)\n"
    "    swc1 $f1, 0x4($4)\n"
    "    nop\n"
    "    addi $31, $25, 0x0\n"
    "    swc1 $f4, 0x10($4)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x14($4)\n"
);
