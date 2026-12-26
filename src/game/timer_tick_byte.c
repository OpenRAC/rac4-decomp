#include "asm_func.h"

/* Tick the unsigned byte timer at $4. Return 1 if it was already zero,
 * 2 if this tick reached zero, and 0 if time remains.
 * Retail has no compiler prologue. SN GCC does not emit trapping addi or
 * use pmaxw on $1 to clamp a byte in the branch delay slot. The OpenRAC
 * rac3-decomp PAL source src/levels/shared/L01_0040E020.c identifies
 * the matching func_L01_0040E020 as hand-written assembly. */
ASM_FUNC(func_00453568,
    "    lbu $1, 0($4)\n"
    "    addi $2, $0, 1\n"
    "    beq $1, $0, .Lbyte_done\n"
    "    pmaxw $1, $1, $2\n"
    "    addi $1, $1, -1\n"
    "    addi $2, $0, 0\n"
    "    bgtz $1, .Lbyte_done\n"
    "    sb $1, 0($4)\n"
    "    addi $2, $0, 2\n"
    "    nop\n"
    ".Lbyte_done:\n"
    "    jr $31\n"
    "    nop\n"
);
