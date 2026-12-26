#include "common.h"
#include "asm_func.h"

/* The material of the last collision: the low four bits of the hit at D_00239740 + 0x1C, or -1 without one.
 * Hand-written: it adds with trapping add and addi, which SN GCC never emits, and $1 is an ordinary register in
 * it. rac3's func_003D5630 is the same routine and is hand-written assembly there. */
ASM_FUNC(func_00445488,
    "    lui $1, %hi(D_00239740)\n"
    "    addiu $1, $1, %lo(D_00239740)\n"
    "    lw $2, 0x1C($1)\n"
    "    addi $3, $0, 0xF\n"
    "    bltz $2, .L00445488_none\n"
    "    and $2, $2, $3\n"
    "    beq $2, $3, .L00445488_none\n"
    "    nop\n"
    "    jr $31\n"
    "    nop\n"
    ".L00445488_none:\n"
    "    jr $31\n"
    "    addi $2, $0, -0x1\n"
);
