#include "asm_func.h"

/* Allocate a run of $4 bits and return its starting bit index. Skip full
 * words, then step the mask by the run length. If every group in the word
 * is occupied, resume at the next word. Commit the bits on return.
 * Retail uses trapping addi, add and sub without a compiler stack frame.
 * OpenRAC/rac3-decomp marks the matching PAL twin func_003C78E0 as
 * handwritten in src/frontbin/3C6FB0.c. */
ASM_FUNC(func_00470398,
    "    addi $2, $0, -32\n"
    "    lui $1, %hi(D_002640E0)\n"
    "    addiu $1, $1, %lo(D_002640E0)\n"
    "    addi $8, $0, 1\n"
    "    addi $7, $4, 0\n"
    "    sllv $8, $8, $4\n"
    "    addi $8, $8, -1\n"
    "    nop\n"
    ".Lnext_word:\n"
    "    lwu $3, 0($1)\n"
    "    addi $4, $0, -1\n"
    "    dsrl32 $4, $4, 0\n"
    "    addi $1, $1, 4\n"
    "    beq $3, $4, .Lnext_word\n"
    "    addi $2, $2, 32\n"
    "    addi $4, $8, 0\n"
    "    addi $6, $0, 0\n"
    ".Ltry_group:\n"
    "    and $5, $3, $4\n"
    "    dsllv $4, $4, $7\n"
    "    nop\n"
    "    nop\n"
    "    bne $5, $0, .Ltry_group\n"
    "    add $6, $6, $7\n"
    "    sub $6, $6, $7\n"
    "    addi $5, $0, 32\n"
    "    beq $6, $5, .Lnext_word\n"
    "    dsrlv $4, $4, $7\n"
    "    add $2, $2, $6\n"
    "    or $3, $3, $4\n"
    "    jr $31\n"
    "    sw $3, -4($1)\n"
);
