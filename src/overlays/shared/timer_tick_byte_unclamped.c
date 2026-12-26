#include "common.h"
#include "asm_func.h"

/* Count the byte at $4 down. Returns 1 if it was already 0, 2 if it has just run out, else 0.
 * Hand-written: it adds with trapping add and addi, which SN GCC never emits, and counts in $1. func_00453538 is
 * the same for a halfword and is hand-written too. */
ASM_FUNC(func_L00_005BCA48,
    "    lbu $1, 0x0($4)\n"
    "    addi $2, $0, 0x1\n"
    "    beq $1, $0, .LL00_005BCA48_return\n"
    "    addi $1, $1, -0x1\n"
    "    addi $2, $0, 0x0\n"
    "    bgtz $1, .LL00_005BCA48_return\n"
    "    sb $1, 0x0($4)\n"
    "    jr $31\n"
    "    addi $2, $0, 0x2\n"
    ".LL00_005BCA48_return:\n"
    "    jr $31\n"
    "    nop\n"
);
