#include "common.h"
#include "asm_func.h"

/* The time in 147456000 ticks a second: the 16-bit count of timer 0 below its overflows, with an overflow that no
 * interrupt has counted yet added in.
 * Hand-written: lwu for the count, daddiu, and $8 to $10 with $3 to $7 free; rac3-decomp keeps the same routine as
 * assembly (timer_ticks_unlocked). */
ASM_FUNC(func_0012E320,
    "    lui $3, 0x1000\n"
    "    lui $4, %hi(D_00165D28)\n"
    "    ori $3, $3, 0x1000\n"
    "    lwu $2, 0x0($3)\n"
    "    lw $8, 0x10($3)\n"
    "    ld $10, %lo(D_00165D28)($4)\n"
    "    andi $9, $8, 0x800\n"
    "    beq $9, $0, .L0012E34C\n"
    "    addiu $9, $0, 0x2\n"
    "    lwu $2, 0x0($3)\n"
    "    daddiu $10, $10, 0x1\n"
    ".L0012E34C:\n"
    "    andi $8, $8, 0x3\n"
    "    dsll $10, $10, 16\n"
    "    movz $9, $0, $8\n"
    "    or $2, $2, $10\n"
    "    dsllv $9, $9, $8\n"
    "    dsllv $2, $2, $9\n"
    "    jr $31\n"
    "    nop\n"
);
