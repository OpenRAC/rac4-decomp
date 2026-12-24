#include "common.h"
#include "asm_func.h"

/* Bits 5 and 6 of the surface word (+0x1C) of the last collision, D_00239740, as a number from 0 to 3, or -1 if
 * the word is negative.
 * Hand-written: it loads its constants with trapping addi, which SN GCC never emits, and keeps the address in $1. */
ASM_FUNC(func_004454B8,
    "    lui $1, %hi(D_00239740)\n"
    "    addiu $1, $1, %lo(D_00239740)\n"
    "    lw $2, 0x1C($1)\n"
    "    addi $3, $0, 0x60\n"
    "    bltz $2, .L004454B8_none\n"
    "    and $2, $2, $3\n"
    "    jr $31\n"
    "    srl $2, $2, 5\n"
    ".L004454B8_none:\n"
    "    jr $31\n"
    "    addi $2, $0, -0x1\n"
);
