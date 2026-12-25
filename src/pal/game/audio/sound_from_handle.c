#include "common.h"
#include "asm_func.h"

/* Look up the sound with the handle $4: slot in the low six bits, serial number above. Returns its slot, or 0 if
 * the slot has been given to another one since.
 * Hand-written: it adds with trapping add and addi, which SN GCC never emits, even to copy and to clear a
 * register, and pairs its loads with nops by hand. Its values are in $8 to $13 while $4 to $7 are free, which SN
 * GCC takes first. */
ASM_FUNC(func_004546C8,
    "    .set nomacro\n"
    "    lw $3, D_0021FD70\n"
    "    add $2, $0, $0\n"
    "    andi $8, $4, 0x3F\n"
    "    addi $12, $0, 0x3F\n"
    "    beq $8, $12, .L00454700\n"
    "    andi $9, $4, 0xFFFF\n"
    "    sll $10, $8, 7\n"
    "    srl $9, $9, 6\n"
    "    add $12, $10, $3\n"
    "    nop\n"
    "    lh $13, 0x58($12)\n"
    "    nop\n"
    "    beql $9, $13, .L00454700\n"
    "    add $2, $0, $12\n"
    ".L00454700:\n"
    "    jr $31\n"
    "    nop\n"
    "    .set macro\n"
);
