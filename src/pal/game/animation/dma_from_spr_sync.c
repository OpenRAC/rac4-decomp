#include "asm_func.h"

/* Wait until DMA channel 8 (scratchpad to memory) has stopped: poll the start bit of its control register.
 * What follows the first return is never reached: the end of another waiting routine, with a branch into func_0046A100.
 * Hand-written: $1 holds the register's address, no slot is filled, the loop goes back with j to an address, there is no
 * compiler frame and there is code behind the return. It is the wait that belongs to func_0046A100 (func_00469840 on
 * NTSC-U), which is hand-written for the same reasons; the comment there names rac3-decomp's enclosing func_003A01C0. */
ASM_FUNC(func_0046A140,
    ".L0046A140:\n"
    "    lui $1, %hi(D_10000000)\n"
    "    ori $1, $1, %lo(D_10000000 + 0xD000)\n"
    ".L0046A148:\n"
    "    lw $2, 0x0($1)\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    andi $2, $2, 0x100\n"
    "    nop\n"
    "    beq $2, $0, .L0046A170\n"
    "    nop\n"
    ".L0046A168:\n"
    "    j .L0046A148\n"
    "    nop\n"
    ".L0046A170:\n"
    "    jr $31\n"
    "    nop\n"
    "    andi $9, $9, 0x100\n"
    "    nop\n"
    "    bne $9, $0, .L0046A168\n"
    "    nop\n"
    "    bgtz $6, .L0046A140 - 0x30\n"
    "    nop\n"
    "    jr $31\n"
    "    nop\n"
);
