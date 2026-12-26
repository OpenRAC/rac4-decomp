#include "asm_func.h"

/* Dispatch each active 64-byte entry through the table indexed by its
 * first byte. A negative second byte skips the callback. Keep the next
 * entry and the end pointer across calls in GP-relative storage.
 * Retail saves the return address off GP without opening a stack frame
 * and uses trapping addi and add. OpenRAC/rac3-decomp marks the PAL
 * twin func_003CD350 as handwritten in src/frontbin/3CD108.c. */
ASM_FUNC(func_00490BC8,
    ".set nomacro\n"
    "    sd $31, D_002214F8\n"
    "    nop\n"
    "    lw $7, D_002214E8\n"
    "    lw $6, D_002214E0\n"
    "    addi $7, $7, 1\n"
    "    sll $7, $7, 6\n"
    "    add $7, $7, $6\n"
    "    la $1, D_00221500\n"
    "    sw $7, 4($1)\n"
    "    nop\n"
    ".Lscan_entry:\n"
    "    lb $1, 1($6)\n"
    "    nop\n"
    "    beq $6, $7, .Ldispatch_done\n"
    "    lbu $2, 0($6)\n"
    "    bltz $1, .Lscan_entry\n"
    "    addi $6, $6, 64\n"
    "    sll $2, $2, 2\n"
    "    lui $3, %hi(D_002706C0)\n"
    "    addiu $3, $3, %lo(D_002706C0)\n"
    "    sw $6, D_00221500\n"
    "    add $2, $2, $3\n"
    "    pref 0, 0($6)\n"
    "    lw $2, 0($2)\n"
    "    nop\n"
    "    jalr $31, $2\n"
    "    addi $4, $6, -64\n"
    "    lw $6, D_00221500\n"
    "    la $7, D_00221500\n"
    "    j .Lscan_entry\n"
    "    lw $7, 4($7)\n"
    ".Ldispatch_done:\n"
    "    ld $31, D_002214F8\n"
    "    nop\n"
    "    jr $31\n"
    "    nop\n"
    ".set macro\n"
);
