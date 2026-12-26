#include "common.h"
#include "asm_func.h"

/* Count the halfword at $4 down. Returns 1 if it was already 0, 2 if it has just run out, else 0.
 * Hand-written: it uses trapping addi, which SN GCC never emits, and counts in $1.
 * func_00453508 is the same for a signed halfword. */
ASM_FUNC(func_00453538,
    "    lhu $1, 0x0($4)\n"
    "    addi $2, $0, 0x1\n"
    "    beq $1, $0, .L00453538_return\n"
    "    addi $1, $1, -0x1\n"
    "    addi $2, $0, 0x0\n"
    "    bgtz $1, .L00453538_return\n"
    "    sh $1, 0x0($4)\n"
    "    jr $31\n"
    "    addi $2, $0, 0x2\n"
    ".L00453538_return:\n"
    "    jr $31\n"
    "    nop\n"
);
