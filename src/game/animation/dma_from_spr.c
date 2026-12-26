#include "common.h"
#include "asm_func.h"

/* Start a scratchpad-to-memory DMA transfer: $6 = the scratchpad offset, $5 = the quadwords, $4 = the destination. The
 * delay slot of the return starts the channel; the caller waits in func_00469880.
 * Hand-written: no compiler frame, the channel's base stays in $1 over the stores, and code behind func_00469880
 * branches into the middle of it. */
ASM_FUNC(func_00469840,
    "    lui $1, %hi(D_10000000)\n"
    "    ori $1, $1, %lo(D_10000000 + 0xD000)\n"
    "    sw $6, 0x80($1)\n"
    "    sw $5, 0x20($1)\n"
    ".L00469840_channel:\n"
    "    sw $4, 0x10($1)\n"
    "    ori $2, $0, 0x100\n"
    "    jr $31\n"
    "    sw $2, 0x0($1)\n"
);

/* Each of the DMA routines starts on 64 bytes, and func_00469880 branches into func_00469840. */
__asm__(".section .text\n    .align 6\n");

/* Wait until the scratchpad-to-memory DMA channel has stopped.
 * Hand-written: the channel's base is in $1, the loop goes back with a jump of its own, and the lines behind the
 * return are what is left of an older loop: they test $9 and $6, which nothing sets, and branch to the jump above and
 * into func_00469840. */
ASM_FUNC(func_00469880,
    "    lui $1, %hi(D_10000000)\n"
    "    ori $1, $1, %lo(D_10000000 + 0xD000)\n"
    ".L00469880_test:\n"
    "    lw $2, 0x0($1)\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    andi $2, $2, 0x100\n"
    "    nop\n"
    "    beq $2, $0, .L00469880_done\n"
    "    nop\n"
    ".L00469880_again:\n"
    "    j .L00469880_test\n"
    "    nop\n"
    ".L00469880_done:\n"
    "    jr $31\n"
    "    nop\n"
    "    andi $9, $9, 0x100\n"
    "    nop\n"
    "    bne $9, $0, .L00469880_again\n"
    "    nop\n"
    "    bgtz $6, .L00469840_channel\n"
    "    nop\n"
    "    jr $31\n"
    "    nop\n"
);
